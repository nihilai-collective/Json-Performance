
----
### Marine IK Reverse Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2513.86 | 0.179986 | 735.683ms | 18245 | 2560 | 397303 | 6921.54 | 1.01255 | 0.980972 | 1(Win) | true |
| simdjson (reflection) | 2357.62 | 0.1054 | 748.68ms | 18245 | 4890 | 295891 | 7380.22 | 0.0424865 | 1.04638 | 2(Loss) | true |
| Jsonifier | 2222.76 | 0.0576738 | 777.389ms | 18245 | 40 | 815.307 | 7828.02 | 0.156841 | 1.10979 | 3(Loss) | true |
| simdjson (ondemand) | 1898.78 | 0.309605 | 921.139ms | 18245 | 320 | 257575 | 9163.66 | 0.639526 | 1.30009 | 4(Loss) | true |
| Glaze | 1778.52 | 0.0682204 | 991.331ms | 18245 | 40 | 1781.79 | 9783.27 | 0.104066 | 1.38838 | 5(Loss) | true |
