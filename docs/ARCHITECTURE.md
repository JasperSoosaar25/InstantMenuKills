# Architecture

## Scope

Instant Menu Kills modifies only `MenuGameLayer`, which owns the animated players behind
the Geometry Dash main menu.

It never hooks `PlayLayer`, so level deaths and normal gameplay are outside the mod's scope.

## Why a normal reset hook was not enough

The built-in menu uses one `m_playerObject`, but other Geode mods can create additional
`PlayerObject` instances or replace `MenuGameLayer::resetPlayer()`.

A reset hook can therefore:

- See only the built-in player.
- Be bypassed by a replacement hook.
- Run while `m_isDestroyingPlayer` still describes a previous death.
- Miss reused players managed by another mod.

## Independent scanner

`InstantMenuKills::scanAndKillMenuPlayers` is scheduled directly on `MenuGameLayer`.

Every frame it:

1. Recursively walks child nodes.
2. Uses `typeinfo_cast<PlayerObject*>` to discover menu players.
3. Includes `m_playerObject` explicitly when it is outside the discovered hierarchy.
4. Stores per-object lifecycle state in an `unordered_map`.
5. Rearms an object when its X coordinate jumps backwards or crosses into the left spawn
   region.
6. Queues the object for death on the first visible-edge frame.

## Genuine death routing

`MenuGameLayer::destroyPlayer()` acts on `m_playerObject`.

For an extra discovered player, the mod temporarily:

1. Saves the original `m_playerObject`.
2. Points `m_playerObject` to the target.
3. Clears the global destroying flag for that call.
4. Calls the original `destroyPlayer()`.
5. Restores the original pointer and appropriate flag state.

Extra players are processed before the built-in player so the final global state belongs
to Geometry Dash's normal built-in lifecycle.

## Statistic safeguard

The **Destroyed Players** statistic uses key `9`.

Before a kill, the mod reads the value. After the genuine death call, it checks again.
A fallback `incrementStat("9", 1)` runs only when the value did not increase.

This prevents both missed counts and double counting.

## Complexity

For the small number of menu objects involved, the recursive scan is inexpensive. State is
kept only for currently discovered player pointers and stale entries are removed each frame.
