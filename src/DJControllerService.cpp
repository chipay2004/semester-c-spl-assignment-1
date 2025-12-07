#include "DJControllerService.h"
#include "MP3Track.h"
#include "WAVTrack.h"
#include <iostream>
#include <memory>

DJControllerService::DJControllerService(size_t cache_size)
    : cache(cache_size) {}
/**
 * TODO: Implement loadTrackToCache method
 */
int DJControllerService::loadTrackToCache(AudioTrack& track)
{
    
    if(cache.contains(track.get_title())){cache.get(track.get_title()); return TRACK_FOUND_AND_REFRESHED;} 
    PointerWrapper<AudioTrack> audio_track = track.clone();
    AudioTrack* curr_track_ptr = audio_track.release();
    if(!curr_track_ptr)
    {
        std::cerr << "ERROR: Clone failed!"<< std::endl;
        return TRACK_CLONING_FAILED;
    }
    curr_track_ptr->load();
    curr_track_ptr->analyze_beatgrid();
    PointerWrapper<AudioTrack> reWrapped_track = curr_track_ptr.clone();
    bool cache_res = cache.put(std::move(reWrapped_track));
    return cache_res ? (TRACK_INSERTED_WITH_EVICTION) : (TRACK_INSERTED_NO_EVICTION);
    
}

void DJControllerService::set_cache_size(size_t new_size) {
    cache.set_capacity(new_size);
}
//implemented
void DJControllerService::displayCacheStatus() const {
    std::cout << "\n=== Cache Status ===\n";
    cache.displayStatus();
    std::cout << "====================\n";
}

/**
 * TODO: Implement getTrackFromCache method
 */
AudioTrack* DJControllerService::getTrackFromCache(const std::string& track_title) 
{
    
    return cache.get(track_title);

}
