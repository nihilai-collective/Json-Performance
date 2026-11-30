
----
### Instruments Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2832.15 | 0.0983637 | 874.161ms | 4669 | 80 | 191.327 | 1572.2 | 0.218323 | 1.86441 | 7.26301 | 1.47505 | 0.0016224 | 1.33862e-05 | 0 | 1(Win) | true |
| Glaze | 2071.34 | 0.0658087 | 938.654ms | 4669 | 4890 | 9786.33 | 2149.67 | 0.136383 | 2.50744 | 9.62519 | 1.82544 | 0.00100471 | 4.75223e-05 | 1.74321e-05 | 2(Loss) | true |
| Jsonifier (two-stage) | 1972.36 | 0.123659 | 945.736ms | 4669 | 4890 | 38109.8 | 2257.55 | 0.0827632 | 2.63821 | 10.4943 | 1.81645 | 0.00115324 | 4.41497e-05 | 1.44976e-05 | 3(Loss) | true |
| simdjson (reflection) | 1698.79 | 0.0522652 | 986.326ms | 4669 | 4890 | 9176.98 | 2621.1 | 0.00280336 | 3.04831 | 12.3752 | 1.81131 | 0.00078265 | 4.86172e-05 | 1.89651e-05 | 4(Loss) | true |
| simdjson (ondemand) | 1347.3 | 0.31547 | 1053.67ms | 4669 | 160 | 17392.1 | 3304.9 | 0.0166392 | 3.86331 | 14.809 | 2.54894 | 0.00151398 | 3.34654e-05 | 8.0317e-06 | 5(Loss) | true |
