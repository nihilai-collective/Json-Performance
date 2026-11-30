
----
### Twitter Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 888.538 | 0.0670746 | 1024.28ms | 2821 | 80 | 329.959 | 3027.8 | 0.0619645 | 5.87705 | 24.5604 | 4.57852 | 0.00251684 | 3.98795e-05 | 8.86211e-06 | 1(Win) | true |
| simdjson (ondemand) | 367.365 | 0.135184 | 1462.41ms | 2821 | 640 | 62724.6 | 7323.27 | 0.00473639 | 14.0497 | 66.9412 | 11.5215 | 0.0117977 | 9.58215e-05 | 5.26188e-05 | 2(Loss) | true |
