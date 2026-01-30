Note that in the explosion examples that use an array of 1000 floats to add "randomness"
(TexturesAndLightsExplode4, TexturesAndLightsExplode5, and TexturesAndLightsExplode6)
you may get shader linking errors on some hardware.  This could be caused by hardware 
limitations or actual bugs in the hardware drivers.  For example, these examples work
fine on my integrated Intel 630 but produce an error on my NVidia GTX 1050 on the same 
machine running Windows 10.  The same thing happens on a Linux Mint 20 machine with older
hardware, integrated Intel works fine but the NVidia card does not.  This has been logged
by NVidia as a bug as late as 12/17/2020.  

TexturesAndLightsExplode7 uses a workaround that does not use a uniform array but loads
random numbers as another data field for each vertex.  
