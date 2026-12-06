
----
### Twitter Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 7413.21 | 0.0319405 | 8937.52ms | 631514 | 4890 | 3.29265e+06 | 81241.3 | 0.011713 | 0.683259 | 3.65395 | 0.541611 | 0.000778828 | 2.91182e-06 | 1.90311e-06 | 1(Win) | true |
| simdjson (ondemand) | 5633.76 | 0.0444472 | 5864.91ms | 631514 | 1280 | 2.8898e+06 | 106902 | 0.027138 | 0.894696 | 4.61953 | 0.640355 | 0.00152981 | 3.14844e-06 | 1.86185e-06 | 2(Loss) | true |
