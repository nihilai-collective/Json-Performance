
----
### Discord Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2748.99 | 0.20838 | 3646.27ms | 83958 | 40 | 147350 | 29126.5 | 0.0464856 | 1.87377 | 9.32245 | 1.70928 | 0.00268855 | 2.17371e-05 | 1.75683e-05 | 1(Win) | true |
| simdjson (ondemand) | 1975.58 | 0.0264965 | 4774.79ms | 83958 | 2560 | 295226 | 40529.2 | 0.161507 | 2.56714 | 11.5223 | 2.00193 | 0.006718 | 9.25407e-06 | 3.54995e-06 | 2(Loss) | true |
