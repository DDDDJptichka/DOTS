#pragma once

enum class PlayerId{

    FIRST,
    SECOND

};

inline PlayerId operator!(PlayerId id){

    if (id == PlayerId::FIRST){

        return PlayerId::SECOND;

    }

    return PlayerId::FIRST;

};