
----
### Github Events Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1801.66 | 0.100485 | 844.036ms | 2158 | 2560 | 3372.86 | 1142.3 | 0.247784 | 2.91114 | 10.6061 | 1.93049 | 0.000468641 | 5.28557e-05 | 1.32139e-05 | 1(Win) | true |
| simdjson (ondemand) | 1780.99 | 0.0837931 | 839.219ms | 2158 | 2560 | 2400.14 | 1155.55 | 0.010007 | 2.99066 | 10.8814 | 1.94393 | 0.00117278 | 8.48949e-05 | 4.50721e-05 | 2(Loss) | true |
