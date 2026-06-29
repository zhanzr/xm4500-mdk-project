# FreeRTOS + DSP + Logic Analysis Demo
## Only keep necessary signal
![Trace Config](images/mdk_trace_config.png)

## Enable the CMSIS Event Record
![Event Recorder](images/cmsis_package_config.png)
```C
#include "EventRecorder.h"


  EventRecorderInitialize(EventRecordAll, 1);
```

## At most 4 channels
![Signal Screenshot](images/logic_anaysis_output_4_signal.png)