#include "DJLibraryService.h"
#include "SessionFileParser.h"
#include "MP3Track.h"
#include "WAVTrack.h"
#include <iostream>
#include <memory>
#include <filesystem>



DJLibraryService::~DJLibraryService()
{
    for(AudioTrack* track: library){
        delete track;
        track = nullptr;
    }
    library.clear();
}

DJLibraryService::DJLibraryService(const Playlist& playlist) 
    : playlist(playlist), library() {}
/**
 * @brief Load a playlist from track indices referencing the library
 * @param library_tracks Vector of track info from config
 */
void DJLibraryService::buildLibrary(const std::vector<SessionConfig::TrackInfo>& library_tracks) 
{   
    for(const auto& curr_track : library_tracks)
    {
        if(curr_track.type == MP3)
        {
            library.push_back(new MP3Track(curr_track.title, curr_track.artists, curr_track.duration_seconds
                , curr_track.bpm, curr_track.extra_param1, curr_track.extra_param2));
            //cout << "MP3Track created: " << curr_track.extra_param1 << endl;
        }
        else
        {
            library.push_back(new WAVTrack(curr_track.title, curr_track.artists, curr_track.duration_seconds
                , curr_track.bpm, curr_track.extra_param1, curr_track.extra_param2));
            //cout << "WAVTrack created: " << curr_track.extra_param1 <<"HZ/" <<  curr_track.extra_param2 << "bit" << endl;
        }

    }
    cout << "[INFO] Track library built: " << library_tracks.size() << " tracks loaded" << endl;
    
}

/**
 * @brief Display the current state of the DJ library playlist
 * 
 */
void DJLibraryService::displayLibrary() const {
    std::cout << "=== DJ Library Playlist: " 
              << playlist.get_name() << " ===" << std::endl;

    if (playlist.is_empty()) {
        std::cout << "[INFO] Playlist is empty.\n";
        return;
    }

    // Let Playlist handle printing all track info
    playlist.display();

    std::cout << "Total duration: " << playlist.get_total_duration() << " seconds" << std::endl;
}

/**
 * @brief Get a reference to the current playlist
 * 
 * @return Playlist& 
 */
Playlist& DJLibraryService::getPlaylist() {
    // Your implementation here
    return playlist;
}

/**
 * TODO: Implement findTrack method
 * 
 * HINT: Leverage Playlist's find_track method
 */
AudioTrack* DJLibraryService::findTrack(const std::string& track_title) 
{
    return playlist.find_track(track_title);
}

void DJLibraryService::loadPlaylistFromIndices(const std::string& playlist_name, 
                                               const std::vector<int>& track_indices) 
{
    cout << "[INFO] Loading playlist: " << playlist_name << endl;
    Playlist temp(playlist_name); // temp.head is nullptr => no leaks
    this->playlist = temp;
    int counter = 0;
    for(const auto& curr_index : track_indices)
    {
        if(curr_index >= 1 && (curr_index) <= ((int)library.size()))
        {
            PointerWrapper<AudioTrack> track_to_add = library[curr_index - 1]->clone();
            if(!track_to_add) {cerr << "Error empty track!" << endl;}
            else
            {
                std::string trackName = track_to_add->get_title();
                track_to_add->load();
                track_to_add->analyze_beatgrid();
                playlist.add_track(track_to_add.release());
                //cout << "Added ’"<< trackName << "’ to playlist ’"<< playlist_name <<"’" << endl;
                counter++;
            }
        }
        else
            cout << "[WARNING] Invalid track index: " << curr_index << endl;

    }
    cout << "[INFO] Playlist loaded: "<< playlist_name << " ("<<counter <<" tracks)" << endl;
    
}
/**
 * TODO: Implement getTrackTitles method
 * @return Vector of track titles in the playlist
 */
std::vector<std::string> DJLibraryService::getTrackTitles() const 
{
    std::vector<std::string> titles;
    for(const auto& curr_track : playlist.getTracks())
    {
        titles.push_back(curr_track->get_title());
    }
    return titles;
}