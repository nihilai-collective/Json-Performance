
----
### Instruments Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2689.01 | 0.0742433 | 169.461ms | 4669 | 80 | 120.911 | 1655.89 | 0.238355 | 0.905799 | 1(Win) | true |
| Jsonifier (two-stage) | 2237.54 | 0.070149 | 205.373ms | 4669 | 40 | 77.9487 | 1990 | 0.0351883 | 1.09089 | 2(Loss) | true |
| simdjson (reflection) | 1612.83 | 0.0971363 | 277.521ms | 4669 | 30 | 215.752 | 2760.8 | 0.0217376 | 1.52147 | 3(Loss) | true |
| Glaze | 1593.32 | 0.10046 | 280.005ms | 4669 | 30 | 236.455 | 2794.6 | 0.204382 | 1.53877 | 4(Loss) | true |
| simdjson (ondemand) | 1051.8 | 0.557437 | 433.182ms | 4669 | 640 | 356413 | 4233.42 | 0.117582 | 2.33879 | 5(Loss) | true |
