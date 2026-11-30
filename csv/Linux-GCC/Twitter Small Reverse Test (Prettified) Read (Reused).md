
----
### Twitter Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1128.15 | 0.0443428 | 1044.77ms | 3770 | 4890 | 9765.72 | 3186.94 | 0.137295 | 4.59404 | 19.3602 | 3.5183 | 0.00256177 | 6.12954e-05 | 2.09381e-05 | 1(Win) | true |
| simdjson (ondemand) | 532.83 | 0.0744323 | 1404.21ms | 3770 | 320 | 8071.94 | 6747.65 | 0.0352562 | 9.69393 | 43.4401 | 8.67348 | 0.00982759 | 4.22745e-05 | 1.65782e-06 | 2(Loss) | true |
