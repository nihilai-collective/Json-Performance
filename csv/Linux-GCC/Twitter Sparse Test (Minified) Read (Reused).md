
----
### Twitter Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 8871.13 | 0.0935653 | 5817.68ms | 466906 | 640 | 1.4116e+06 | 50193.9 | 0.012173 | 0.570795 | 2.9317 | 0.382964 | 0.000797313 | 1.26163e-06 | 4.6851e-07 | 1(Win) | true |
| simdjson (ondemand) | 7094.09 | 0.0133026 | 7074.18ms | 466906 | 4890 | 340915 | 62767.2 | 0.12959 | 0.711843 | 3.5821 | 0.369565 | 0.000945339 | 2.24425e-06 | 1.2925e-06 | 2(Loss) | true |
