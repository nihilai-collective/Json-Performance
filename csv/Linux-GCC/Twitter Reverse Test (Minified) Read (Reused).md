
----
### Twitter Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 982.294 | 0.0831992 | 6079.35ms | 466906 | 640 | 9.1032e+07 | 453302 | 0.118802 | 5.19926 | 20.2034 | 3.8988 | 0.0248398 | 0.00144148 | 2.00623e-05 | 1(Win) | true |
| simdjson (ondemand) | 440.839 | 0.0686102 | 6518.47ms | 466906 | 320 | 1.53683e+08 | 1.01007e+06 | 0.114914 | 11.4349 | 46.4599 | 9.46524 | 0.0704636 | 0.000493053 | 4.04792e-05 | 2(Loss) | true |
