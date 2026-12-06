
----
### Discord Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3198.86 | 0.0164477 | 3515.76ms | 83958 | 4890 | 82881.2 | 25030.4 | 0.173678 | 1.58585 | 8.24655 | 1.47458 | 0.00205017 | 6.45955e-06 | 2.85467e-06 | 1(Win) | true |
| simdjson (ondemand) | 2196.74 | 0.0160116 | 4651.24ms | 83958 | 4890 | 166551 | 36448.9 | 0.116784 | 2.30919 | 10.4875 | 1.77772 | 0.0067033 | 6.4352e-06 | 2.16293e-06 | 2(Loss) | true |
