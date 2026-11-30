
----
### Twitter Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 873.964 | 0.106793 | 1030.24ms | 2821 | 320 | 3458.27 | 3078.29 | 0.19723 | 5.96849 | 25.0128 | 4.55512 | 0.00364676 | 4.2095e-05 | 4.43105e-06 | 1(Win) | true |
| simdjson (ondemand) | 390.247 | 0.0984777 | 1405.31ms | 2821 | 320 | 14748.7 | 6893.88 | 0.00761604 | 13.0209 | 58.827 | 11.8554 | 0.00885989 | 6.20347e-05 | 8.86211e-06 | 2(Loss) | true |
