
----
### Google Maps Response Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1360.99 | 0.060197 | 1028.46ms | 4390 | 320 | 1097.29 | 3076.17 | 0.0646514 | 3.82404 | 17.4467 | 3.19271 | 0.000999431 | 6.05068e-05 | 3.70159e-05 | 1(Win) | true |
| simdjson (ondemand) | 1111.85 | 0.0382895 | 1105.3ms | 4390 | 320 | 665.19 | 3765.46 | 0.401799 | 4.68166 | 19.2834 | 3.59909 | 0.0027285 | 3.34567e-05 | 2.84738e-06 | 2(Loss) | true |
