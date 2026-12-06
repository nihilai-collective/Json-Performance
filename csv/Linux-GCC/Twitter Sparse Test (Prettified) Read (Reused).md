
----
### Twitter Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 9876.59 | 0.0872528 | 6887.04ms | 631514 | 4890 | 1.38427e+07 | 60978.4 | 0.22161 | 0.511668 | 2.61856 | 0.300467 | 0.000638469 | 4.00699e-06 | 1.82636e-06 | 1(Win) | true |
| simdjson (ondemand) | 8507.49 | 0.0220929 | 7859.7ms | 631514 | 2560 | 626196 | 70791.6 | 0.0721607 | 0.59315 | 3.02238 | 0.289424 | 0.000709075 | 2.15257e-06 | 7.86181e-07 | 2(Loss) | true |
