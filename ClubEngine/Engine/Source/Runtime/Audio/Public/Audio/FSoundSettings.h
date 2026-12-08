#pragma once

namespace CE
{

struct FSoundSettings
{
    float       volume      = 1.0;
    float       pitch       = 1.0;
    float       pan         = 0.0;
    bool        spatialize  = false;
    float       maxDistance = 25.0;
    bool        loop        = false;
};

}