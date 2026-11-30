
----
### Google Maps Response Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2660.06 | 0.173182 | 1072.08ms | 9378 | 30 | 1017.11 | 3362.17 | 0.28176 | 1.92461 | 8.71316 | 1.48635 | 0.00130803 | 8.5306e-05 | 5.68707e-05 | 1(Win) | true |
| simdjson (ondemand) | 2366.27 | 0.0640098 | 1112.41ms | 9378 | 1280 | 7491.94 | 3779.6 | 0.0190543 | 2.19084 | 9.42141 | 1.51909 | 0.00153634 | 2.03268e-05 | 8.7472e-06 | 2(Loss) | true |
