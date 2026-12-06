
----
### Canada Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 9212.3 | 0.0850716 | 6173.34ms | 2251027 | 160 | 6.28803e+06 | 233031 | 0.0820758 | 0.549892 | 3.01591 | 0.407742 | 0.00200624 | 0.0496764 | 6.35821e-07 | 1(Win) | true |
| simdjson (ondemand) | 7627.61 | 0.0255785 | 7379.23ms | 2251027 | 640 | 3.31675e+06 | 281444 | 0.114101 | 0.662445 | 3.51732 | 0.393438 | 0.00181235 | 0.0487321 | 1.24735e-06 | 2(Loss) | true |
