
----
### Twitter Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 9282.73 | 0.0407601 | 7268.85ms | 631514 | 2560 | 1.79029e+06 | 64879.5 | 1.86644e-05 | 0.543027 | 2.5732 | 0.318506 | 0.000548601 | 5.661e-06 | 3.53379e-06 | 1(Win) | true |
| simdjson (ondemand) | 8360.68 | 0.0542057 | 8010.87ms | 631514 | 640 | 975782 | 72034.7 | 0.035538 | 0.609288 | 2.89325 | 0.286863 | 0.000707494 | 4.82471e-06 | 1.97195e-06 | 2(Loss) | true |
