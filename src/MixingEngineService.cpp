#include "MixingEngineService.h"
#include <iostream>
#include <memory>


/**
 * TODO: Implement MixingEngineService constructor
 */
MixingEngineService::MixingEngineService()
    : decks(), active_deck(1), auto_sync(false), bpm_tolerance(0)
{
    decks[0] = nullptr, decks[1] = nullptr;
    cout << "[MixingEngineService] Initialized with 2 empty decks." << endl;
}

/**
 * TODO: Implement MixingEngineService destructor
 */
MixingEngineService::~MixingEngineService()
{
    cout << "[MixingEngineService] Cleaning up decks..."  << endl;
    for(int i = 0; i < 2; i++)
    {
        if(decks[i] != nullptr) delete decks[i];
        decks[i] = nullptr;
    }
}


/**
 * TODO: Implement loadTrackToDeck method
 * @param track: Reference to the track to be loaded
 * @return: Index of the deck where track was loaded, or -1 on failure
 */
int MixingEngineService::loadTrackToDeck(const AudioTrack& track) 
{
    cout << "\n=== Loading Track to Deck ==="  << endl;
    PointerWrapper<AudioTrack> track_to_load = track.clone();
    if(!track_to_load)
    {
        std::cerr << "[ERROR] Track: "<< track.get_title() <<" failed to clone" << endl;
        return FAILED_TO_CLONE_TRACK;
    }
    int target_deck = findTargetDeck();
    cout << "[Deck Switch] Target deck: " << target_deck << endl;

    if(decks[target_deck])
    {
        delete decks[target_deck];
        decks[target_deck] = nullptr;
    }
    track_to_load->load();
    track_to_load->analyze_beatgrid();
    
    if(decks[active_deck] && auto_sync && !can_mix_tracks(std::move(track_to_load)))
    {
        sync_bpm(track.clone());
    }

    decks[target_deck] = track.clone().release();
    cout << "[Load Complete] '"<< track.get_title()<<"' is now loaded on deck "<< target_deck << endl;
    // if(decks[active_deck])
    // {
    //     //cout << "[Unload] Unloading previous deck " << active_deck << " (" << decks[active_deck]->get_title() << ")" << endl;
    //     delete decks[active_deck];
    //     decks[active_deck] = nullptr;
    // }
    active_deck = target_deck;
    cout << "[Active Deck] Switched to deck " << target_deck << endl;
    displayDeckStatus();
    return target_deck;
}

int MixingEngineService::findTargetDeck()
{
    return (1 - active_deck);
}


/**
 * @brief Display current deck status
 */
void MixingEngineService::displayDeckStatus() const {
    std::cout << "\n=== Deck Status ===\n";
    for (size_t i = 0; i < 2; ++i) {
        if (decks[i])
            std::cout << "Deck " << i << ": " << decks[i]->get_title() << "\n";
        else
            std::cout << "Deck " << i << ": [EMPTY]\n";
    }
    std::cout << "Active Deck: " << active_deck << "\n";
    std::cout << "===================\n";
}

/**
 * TODO: Implement can_mix_tracks method
 * 
 * Check if two tracks can be mixed based on BPM difference.
 * 
 * @param track: Track to check for mixing compatibility
 * @return: true if BPM difference <= tolerance, false otherwise
 */
bool MixingEngineService::can_mix_tracks(const PointerWrapper<AudioTrack>& track) const
{   if(!decks[active_deck] || !track){cout << "[Sync BPM] Cannot sync - one of the decks is empty."; return false;}
    return std::abs(track->get_bpm() - decks[active_deck]->get_bpm()) <= bpm_tolerance ? true : false;
}

/**
 * TODO: Implement sync_bpm method
 * @param track: Track to synchronize with active deck
 */
void MixingEngineService::sync_bpm(const PointerWrapper<AudioTrack>& track) const 
{
    if(!decks[active_deck] || !track){cout << "[Sync BPM] Cannot sync - one of the decks is empty."; return;}
    int original = track->get_bpm();
    track->set_bpm((original + decks[active_deck]->get_bpm()) / 2);  
    cout << "[Sync BPM] Syncing BPM from " << original << " to " << track->get_bpm() << endl;
}
