
----
### Apache Builds Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2253.22 | 0.0351949 | 6006.1ms | 124597 | 1280 | 440938 | 52735.7 | 0.0516239 | 2.24192 | 10.1613 | 1.93276 | 0.00552193 | 5.01617e-06 | 1.72431e-06 | 1(Win) | true |
| simdjson (ondemand) | 2022.24 | 0.0591889 | 6610.68ms | 124597 | 640 | 774121 | 58759 | 0.0686896 | 2.49974 | 10.3506 | 1.8213 | 0.00903033 | 7.63712e-06 | 2.83414e-06 | 2(Loss) | true |
