#include "bakkesmod/wrappers/PluginManagerWrapper.h"
#include "bakkesmod/wrappers/GameWrapper.h"
#include "bakkesmod/wrappers/GameObject/PRIWrapper.h"
#include "bakkesmod/wrappers/items/ItemsWrapper.h"
#include "bakkesmod/wrappers/items/ProductWrapper.h"

// This is a "Struct" that matches the data Rocket League sends when checking ownership
struct IsOwnedParams {
    bool ReturnValue; // The game will check this variable to see if you "own" the item
};

BAKKESMOD_PLUGIN(TitleChanger, "Native Title Unlocker", "1.0", PERMISSION_ALL)

void TitleChanger::onLoad() {
    // 1. INTERCEPT OWNERSHIP CHECK
    // Every time the game asks "Does the player own this title?", we say YES.
    gameWrapper->HookEventWithCaller<ObjectWrapper>("Function TAGame.OnlineProduct_TA.IsOwned", 
        [this](ObjectWrapper caller, void* params, std::string eventName) {
            
            ProductWrapper product(caller.memory_address);
            if (!product) return;

            // Slot 14 is the ID for "Player Titles" in Rocket League's database
            if (product.GetSlot().GetId() == 14) {
                // We cast the generic 'params' into our Struct and force the answer to TRUE
                auto p = (IsOwnedParams*)params;
                p->ReturnValue = true;
            }
        });

    LOG("Title Changer Loaded! Open Profile > Tags to see every title.");
}

void TitleChanger::onUnload() {
    // Clean up if necessary
}