
----
### Canada Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1758.97 | 0.085854 | 8817.26ms | 5212421 | 160 | 9.41896e+08 | 2.82606e+06 | 0.0623919 | 2.86881 | 13.0634 | 2.57021 | 0.0103859 | 0.101054 | 0.00135251 | 1(Win) | true |
| simdjson (ondemand) | 1609.46 | 0.172315 | 9697.28ms | 5212421 | 30 | 8.4974e+08 | 3.08858e+06 | 0.0698216 | 3.13946 | 14.7146 | 2.67095 | 0.0104305 | 0.121419 | 0.00121191 | 2(Loss) | true |
