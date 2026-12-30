Read of size 2 at 0x7208000017f4 by thread T1:
  #0 publishes_during_the_ramp coroutine_frame_refcount_race.cpp:121
  #1 std::__n4861::coroutine_handle<void>::resume() const
     /usr/local/include/c++/15.3.0/coroutine:142
  #2 worker coroutine_frame_refcount_race.cpp:163
Previous write of size 2 at 0x7208000017f4 by main thread:
  #0 publishes_during_the_ramp coroutine_frame_refcount_race.cpp:117
  #1 main coroutine_frame_refcount_race.cpp:255
Location is heap block of size 32 at 0x7208000017e0 allocated by main
thread