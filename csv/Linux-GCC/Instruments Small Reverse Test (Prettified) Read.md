
----
### Instruments Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 958.884 | 0.0294007 | 1518.5ms | 7932 | 4890 | 26306.2 | 7888.9 | 0.134027 | 5.37701 | 23.3902 | 4.58888 | 0.00490671 | 7.07445e-05 | 3.99098e-05 | 1(Win) | true |
| simdjson (ondemand) | 400.941 | 0.0336087 | 2612.34ms | 7932 | 1280 | 51465.6 | 18867 | 0.313667 | 12.6682 | 55.5741 | 11.2022 | 0.0354763 | 2.89571e-05 | 6.89454e-06 | 2(Loss) | true |
