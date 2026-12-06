
----
### Discord Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2316.15 | 0.0209794 | 3047.17ms | 56369 | 4890 | 115942 | 23209.9 | 0.36728 | 2.20941 | 10.0867 | 1.78299 | 0.00378176 | 9.06966e-06 | 2.19486e-06 | 1(Win) | true |
| simdjson (ondemand) | 2139.42 | 0.0469599 | 3248.09ms | 56369 | 640 | 89109.5 | 25127.2 | 0.111718 | 2.40352 | 10.4408 | 1.70176 | 0.00489223 | 7.15154e-06 | 1.49683e-06 | 2(Loss) | true |
