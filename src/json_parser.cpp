#include "json_parser.h"

#include <fstream>
#include <stdexcept>
#include <iostream>

void JsonParser::loadFile(const std::string &filepath)
{
    std::ifstream file(filepath);
    if (!file.is_open()) {
        throw std::runtime_error("Could not open JSON file: " + filepath);
    }
    file >> data;
    file.close();
    std::cout << "JSON loaded successfully!\n";
}

// Out of my current vision i am writing this only for my DJ-U-BEE BOT data currently
void JsonParser::buildGraph(Graph& graph){
    if(!data.contains("users") || (!data["users"].is_object())){
        throw std::runtime_error("Invalid Json: users object missing");
    } 

    for(auto& [userId, userData] : data["users"].items()){ // key-value pairs just like a dict.
        Node user;
        user.id = "User_" + userId;
        user.label = "Discord User_" + userId;
        user.type = "USER";
        user.properties["songs_played"] = userData.value("songs_played" , 0); // 0 is the default value.
        user.properties["listening_time"] = userData.value("listening_time" , 0);
        graph.addNode(user);
    }

    if(!data.contains("guilds") || !data["guilds"].is_object()){
        throw std::runtime_error("Invalid Json: guilds object missing");
    }
    for(auto& [guildId, guildData] : data["guilds"].items()){
        Node guild;
        guild.id = "Guild_" + guildId;
        guild.label = guildId;
        guild.type = "GUILD";
        guild.properties["songs_played"] = guildData.value("songs_played" , 0);
        guild.properties["listening_time"] = guildData.value("listening_time" , 0);
        graph.addNode(guild);
    }

    for(auto& [userId,userData] : data["users"].items()){
        if(!userData.contains("guilds") || !userData["guilds"].is_object()){
            throw std::runtime_error("Invalid Json: Guilds object missing from user data");
        }

        for(auto& [guildId, guildData] : userData["guilds"].items()){
            Edge active_in;
            active_in.source = "User_"+ userId;
            active_in.target = "Guild_"+ guildId;
            active_in.type = "ACTIVE_IN";
            active_in.weight = guildData.value("songs_played" , 0);
            graph.addEdge(active_in);
        }
    }

    for(auto& [userId, userData] : data["users"].items()){
        if(!userData.contains("songs") || !userData["songs"].is_object()){
            throw std::runtime_error("Invalid Json: Songs object missing from user data");
        }

        for(auto& [songName, playCount] : userData["songs"].items()){
            std::string songId = "Song_" + songName;
            if(songName.empty()){continue;}
            if(songId.empty()){continue;}
            if(!graph.hasNode(songId)){
                Node song;
                song.label = songName;
                song.type = "SONG";
                song.id = songId;
                graph.addNode(song);
            }

            Edge listens_to;
            listens_to.source = "User_"+userId;
            listens_to.target = songId;
            listens_to.type = "LISTENS_TO";
            listens_to.weight = playCount;
            graph.addEdge(listens_to);

        }
    }

    for(auto& [userId, userData] : data["users"].items()){
        if(!userData.contains("artists") || !userData["artists"].is_object()){
            throw std::runtime_error("Invalid Json: Artists object missing from user data");
        }
        for(auto& [artistName, playCount] : userData["artists"].items()){
            std::string artistId = "Artist_" + artistName;
            if(artistName.empty()){continue;}
            if(artistId.empty()){continue;}
            if(!graph.hasNode(artistId)){
                Node artist;
                artist.label = artistName;
                artist.type = "ARTIST";
                artist.id = artistId;
                graph.addNode(artist);
            }

            Edge listens_to_artist;
            listens_to_artist.source = "User_"+userId;
            listens_to_artist.target = artistId;
            listens_to_artist.type = "LISTENS_TO_ARTIST";
            listens_to_artist.weight = playCount;
            graph.addEdge(listens_to_artist);
        }
    }

    for(auto& [guildId, guildData] : data["guilds"].items()){
        if(!guildData.contains("songs") || !guildData["songs"].is_object()){
            throw std::runtime_error("Invalid Json: songs object missing from guild data");
        }
        for(auto& [songName, playCount] : guildData["songs"].items()){
            std::string songId = "Song_" + songName;
            if(songName.empty()){continue;}
            if(songId.empty()){continue;}
            if(!graph.hasNode(songId)){
                Node song;
                song.label = songName;
                song.type = "SONG";
                song.id = songId;
                graph.addNode(song);
            }
            Edge played;
            played.source = "Guild_"+guildId;
            played.target = songId;
            played.type = "PLAYED";
            played.weight = playCount;
            graph.addEdge(played);
        }
    }
    for(auto& [guildId, guildData] : data["guilds"].items()){
        if(!guildData.contains("artists") || !guildData["artists"].is_object()){
            throw std::runtime_error("Invalid Json: songs object missing from guild data");
        }
        for(auto& [artistName, playCount] : guildData["artists"].items()){
            std::string artistId = "Artist_" + artistName;
            if(artistName.empty()){continue;}
            if(artistId.empty()){continue;}
            if(!graph.hasNode(artistId)){
                Node artist;
                artist.label = artistName;
                artist.type = "ARTIST";
                artist.id = artistId;
                graph.addNode(artist);
            }

            Edge played_artist;
            played_artist.source = "Guild_"+guildId;
            played_artist.target = artistId;
            played_artist.type = "PLAYED_ARTIST";
            played_artist.weight = playCount;
            graph.addEdge(played_artist);
        }
    }

}