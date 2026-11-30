
----
### Twitter Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3146.82 | 0.0749857 | 836.775ms | 3770 | 2560 | 1879.04 | 1142.54 | 0.0114889 | 1.68707 | 6.45305 | 1.05066 | 0.000420673 | 2.26915e-05 | 5.69877e-06 | 1(Win) | true |
| simdjson (ondemand) | 2850.12 | 0.0836951 | 850.795ms | 3770 | 160 | 178.352 | 1261.47 | 0.0148658 | 1.8652 | 7.12042 | 1.09682 | 0.000542109 | 2.98408e-05 | 1.65782e-06 | 2(Loss) | true |
