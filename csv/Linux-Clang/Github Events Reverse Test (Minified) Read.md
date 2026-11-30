
----
### Github Events Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 980.073 | 0.031 | 5937.21ms | 53331 | 2560 | 662530 | 51894.5 | 0.0851096 | 5.16966 | 18.9521 | 3.85088 | 0.0159825 | 4.91477e-05 | 2.68078e-05 | 1(Win) | true |
| simdjson (ondemand) | 434.191 | 0.0540218 | 6380.52ms | 53331 | 2560 | 1.02513e+07 | 117138 | 0.221742 | 11.7026 | 40.7454 | 7.35242 | 0.0752607 | 7.36482e-05 | 4.45332e-05 | 2(Loss) | true |
