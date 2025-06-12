#ifndef __OPYOCOUPLER_DETECTION
#define __OPYOCOUPLER_DETECTION

#include "stdint.h"


//¹âñî¼ì²â

typedef enum {
    NO_CHANGE =0,
    FIRST_BLADE_DETECTED,
    BLADE_DETECTED,
    STOPPED
} BladeStates;

//¹âñî¼ì²âio³õÊ¼»¯
void optocoupler_io_init(void);

//¹âñî¼ì²â
BladeStates detect_blades(void);

BladeStates get_optocoupler_states(void);
#endif


