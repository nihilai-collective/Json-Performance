
----
### Random Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1405.08 | 0.0474268 | 1057.36ms | 4926 | 2560 | 6436.88 | 3343.44 | 0.105448 | 3.68712 | 15.568 | 3.01807 | 0.00357819 | 3.52879e-05 | 8.32636e-06 | 1(Win) | true |
| simdjson (ondemand) | 1083.48 | 0.0424431 | 1185.72ms | 4926 | 2560 | 8669.7 | 4335.85 | 0.0318013 | 4.7764 | 18.4787 | 3.4255 | 0.00518153 | 3.11644e-05 | 5.39231e-06 | 2(Loss) | true |
