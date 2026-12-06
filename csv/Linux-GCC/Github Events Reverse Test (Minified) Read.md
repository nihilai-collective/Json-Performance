
----
### Github Events Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 965.817 | 0.0612268 | 6052.47ms | 53331 | 640 | 665325 | 52660.5 | 0.105912 | 5.28682 | 19.5118 | 3.82291 | 0.015876 | 4.74337e-05 | 1.91024e-05 | 1(Win) | true |
| simdjson (ondemand) | 486.792 | 0.0417727 | 5729.78ms | 53331 | 2560 | 4.87638e+06 | 104481 | 0.00848432 | 10.498 | 36.9324 | 7.4853 | 0.0662209 | 6.55034e-05 | 3.76848e-05 | 2(Loss) | true |
