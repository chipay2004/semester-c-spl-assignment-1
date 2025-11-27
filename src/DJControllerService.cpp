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
    
    if(cache.contains(track.get_title())){cache.get(); return TRACK_FOUND_AND_REFRESHED;} 
    PointerWrapper<AudioTrack> toAdd = track.clone();
    AudioTrack* raw_ptr = toAdd.get();
    if(raw_ptr == nullptr)
    {
        std::cerr << "ERROR: Clone failed!"<< std::endl;
        return 0;
    }
    raw_ptr->load();
    raw_ptr->analyze_beatgrid();
    raw_ptr = nullptr;
    bool cache_res = cache.put(toAdd);
    cache_res ? return TRACK_INSERTED_WITH_EVICTION : return TRACK_INSERTED_NO_EVICTION;
    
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
