
----
### Canada Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 12434.3 | 0.111582 | 5316.04ms | 5373214 | 40 | 8.45805e+06 | 412108 | 0.00500652 | 0.405848 | 1.92226 | 0.193723 | 0.000989873 | 0.0391631 | 7.44433e-07 | 1(Win) | true |
| simdjson (ondemand) | 10794.2 | 0.0621378 | 6148.01ms | 5373214 | 640 | 5.56904e+07 | 474727 | 0.143784 | 0.470031 | 2.23815 | 0.197929 | 0.000926144 | 0.0392096 | 9.37434e-06 | 2(Loss) | true |
