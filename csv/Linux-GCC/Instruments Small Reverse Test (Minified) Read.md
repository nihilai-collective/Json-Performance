
----
### Instruments Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 616.727 | 0.0678254 | 1441.69ms | 4669 | 640 | 15347.1 | 7219.9 | 0.0919096 | 8.35545 | 37.0452 | 7.29942 | 0.00858187 | 3.4804e-05 | 8.36635e-06 | 1(Win) | true |
| simdjson (ondemand) | 239.835 | 0.022109 | 2591.58ms | 4669 | 2560 | 43132.1 | 18565.7 | 0.0394096 | 21.4983 | 94.631 | 19.2808 | 0.0545084 | 0.000243461 | 0.000163395 | 2(Loss) | true |
