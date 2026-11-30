
----
### Twitter Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 6268.14 | 0.0266172 | 6289.24ms | 360584 | 2560 | 545884 | 54861.6 | 0.0208806 | 0.806026 | 4.19473 | 0.647605 | 0.00134306 | 6.23663e-06 | 4.54016e-06 | 1(Win) | true |
| simdjson (ondemand) | 5025.41 | 0.0188274 | 7653.65ms | 360584 | 4890 | 811633 | 68428.2 | 0.0288738 | 1.00528 | 4.98077 | 0.702264 | 0.0019821 | 5.13312e-06 | 3.46632e-06 | 2(Loss) | true |
