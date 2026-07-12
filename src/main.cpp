#include <Geode/Geode.hpp>
#include <Geode/modify/MenuGameLayer.hpp>
#include <Geode/binding/GameStatsManager.hpp>

#include <algorithm>
#include <unordered_map>
#include <unordered_set>
#include <vector>

using namespace geode::prelude;

// Only the animated MenuGameLayer is modified. PlayLayer is never touched.
class $modify(InstantMenuKills, MenuGameLayer) {
    struct PlayerState {
        float lastX = 0.f;
        bool initialized = false;
        bool armed = true;
        bool killedThisPass = false;
    };

    struct Fields {
        std::unordered_map<PlayerObject*, PlayerState> m_playerStates;
        bool m_scanning = false;
        bool m_loggedMultiplePlayers = false;
    };

    void collectMenuPlayers(
        cocos2d::CCNode* node,
        std::vector<PlayerObject*>& output
    ) {
        if (!node) {
            return;
        }

        auto children = node->getChildren();
        if (!children) {
            return;
        }

        for (auto child : CCArrayExt<cocos2d::CCNode*>(children)) {
            if (!child) {
                continue;
            }

            if (auto player = typeinfo_cast<PlayerObject*>(child)) {
                output.push_back(player);
                continue;
            }

            // This also finds players inserted into a container node by
            // another menu-customization mod.
            collectMenuPlayers(child, output);
        }
    }

    void genuinelyDestroyAndCount(PlayerObject* target, bool isBasePlayer) {
        if (!target) {
            return;
        }

        auto stats = GameStatsManager::get();
        int statBefore = stats ? stats->getStat("9") : 0;

        auto originalPlayer = m_playerObject;
        bool originalDestroying = m_isDestroyingPlayer;

        // MenuGameLayer::destroyPlayer() always acts on m_playerObject.
        // Temporarily point it at the exact menu icon we discovered.
        m_playerObject = target;

        // The flag belongs to the one built-in player and can remain true
        // while extra menu players are already alive. Clear it only for this
        // call so the genuine death path cannot reject the target.
        m_isDestroyingPlayer = false;
        MenuGameLayer::destroyPlayer();

        bool resultingDestroying = m_isDestroyingPlayer;

        // Stat 9 is Geometry Dash's Destroyed Players statistic.
        // Normal destroyPlayer() increments it synchronously. The fallback is
        // only used when another mod suppresses that increment.
        if (stats && stats->getStat("9") <= statBefore) {
            stats->incrementStat("9", 1);
        }

        m_playerObject = originalPlayer;

        // Keep GD's resulting death state for its real built-in player.
        // Extra players added by another mod must not permanently lock the
        // single global built-in-player flag.
        m_isDestroyingPlayer =
            isBasePlayer ? resultingDestroying : originalDestroying;
    }

    void scanAndKillMenuPlayers(float) {
        auto fields = m_fields.self();

        if (fields->m_scanning) {
            return;
        }

        fields->m_scanning = true;

        if (!Mod::get()->getSettingValue<bool>("enabled")) {
            fields->m_playerStates.clear();
            fields->m_scanning = false;
            return;
        }

        std::vector<PlayerObject*> players;
        collectMenuPlayers(this, players);

        // Always include the built-in pointer even if another mod moved it
        // outside the normal child hierarchy.
        if (
            m_playerObject &&
            std::find(players.begin(), players.end(), m_playerObject) == players.end()
        ) {
            players.push_back(m_playerObject);
        }

        if (players.size() > 1 && !fields->m_loggedMultiplePlayers) {
            log::info(
                "Detected {} MenuGameLayer PlayerObjects; all-player compatibility is active",
                players.size()
            );
            fields->m_loggedMultiplePlayers = true;
        }

        std::unordered_set<PlayerObject*> seen;
        std::vector<PlayerObject*> candidates;

        float windowWidth = cocos2d::CCDirector::get()->getWinSize().width;

        for (auto player : players) {
            if (!player) {
                continue;
            }

            seen.insert(player);

            auto& state = fields->m_playerStates[player];
            float x = player->getPositionX();

            if (!state.initialized) {
                state.initialized = true;
                state.lastX = x;
                state.armed = true;
                state.killedThisPass = false;
            }

            // GD and menu-icon mods reuse PlayerObject instances by teleporting
            // them from the right side back to a negative X spawn position.
            // This detects that actual lifecycle without resetPlayer hooks.
            bool teleportedBack = x < state.lastX - 40.f;
            bool newlyOffLeft = x < -20.f && state.lastX >= -20.f;

            if (teleportedBack || newlyOffLeft) {
                state.armed = true;
                state.killedThisPass = false;
            }

            // Kill on the first frame the icon reaches the visible left edge.
            // -12 keeps the explosion at the edge instead of halfway across.
            bool enteringVisibleArea = x >= -12.f && x <= windowWidth + 20.f;

            if (
                state.armed &&
                !state.killedThisPass &&
                enteringVisibleArea &&
                player->isVisible()
            ) {
                candidates.push_back(player);
            }

            state.lastX = x;
        }

        // Forget destroyed/replaced PlayerObject pointers.
        for (auto it = fields->m_playerStates.begin();
             it != fields->m_playerStates.end();) {
            if (!seen.contains(it->first)) {
                it = fields->m_playerStates.erase(it);
            } else {
                ++it;
            }
        }

        // Process extra players first and GD's built-in player last, so the
        // final m_isDestroyingPlayer state belongs to the built-in lifecycle.
        std::stable_sort(
            candidates.begin(),
            candidates.end(),
            [this](PlayerObject* a, PlayerObject* b) {
                return (a == m_playerObject) < (b == m_playerObject);
            }
        );

        for (auto player : candidates) {
            auto found = fields->m_playerStates.find(player);
            if (found == fields->m_playerStates.end()) {
                continue;
            }

            found->second.armed = false;
            found->second.killedThisPass = true;

            genuinelyDestroyAndCount(player, player == m_playerObject);
        }

        fields->m_scanning = false;
    }

    bool init() {
        if (!MenuGameLayer::init()) {
            return false;
        }

        // Independent Cocos scheduler: this still runs when another Geode mod
        // replaces resetPlayer() or manages additional players itself.
        this->schedule(
            schedule_selector(InstantMenuKills::scanAndKillMenuPlayers),
            0.f
        );

        return true;
    }
};
