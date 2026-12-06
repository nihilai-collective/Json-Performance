
----
### Twitter Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 8620.94 | 0.0555176 | 5968.07ms | 466906 | 640 | 526250 | 51650.6 | 0.0362391 | 0.585917 | 2.93857 | 0.404645 | 0.000711683 | 1.94432e-06 | 5.72251e-07 | 1(Win) | true |
| simdjson (ondemand) | 6996.15 | 0.140069 | 7160.09ms | 466906 | 40 | 317897 | 63645.9 | 0.118707 | 0.722283 | 3.45794 | 0.366224 | 0.000903447 | 7.97805e-06 | 3.42681e-06 | 2(Loss) | true |
