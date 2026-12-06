
----
### Discord Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3238.85 | 0.0254934 | 3192.26ms | 83958 | 2560 | 101681 | 24721.3 | 0.111766 | 1.58591 | 7.25937 | 1.22334 | 0.00252323 | 7.67218e-06 | 2.83345e-06 | 1(Win) | true |
| simdjson (ondemand) | 3022.52 | 0.0186207 | 3382.66ms | 83958 | 4890 | 118984 | 26490.7 | 0.274425 | 1.68296 | 7.42607 | 1.16214 | 0.00318003 | 1.74155e-05 | 9.03656e-06 | 2(Loss) | true |
