
----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1340.34 | 0.0673262 | 4526.59ms | 53331 | 640 | 417710 | 37945.8 | 0.0485756 | 3.80565 | 13.1213 | 2.49207 | 0.0129581 | 7.16633e-05 | 3.55094e-05 | 1(Win) | true |
| simdjson (ondemand) | 1043.07 | 0.096669 | 5595.58ms | 53331 | 320 | 710974 | 48760.1 | 0.0863258 | 4.8806 | 17.7224 | 3.49393 | 0.0193315 | 3.19936e-05 | 1.40631e-05 | 2(Loss) | true |
