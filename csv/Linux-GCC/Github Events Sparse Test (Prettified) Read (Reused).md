
----
### Github Events Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 9560.64 | 0.0954171 | 1390.03ms | 65103 | 40 | 1535.82 | 6494.02 | 0.0162997 | 0.53243 | 2.54236 | 0.305669 | 0.00065934 | 4.22408e-06 | 0 | 1(Win) | true |
| simdjson (ondemand) | 8175.66 | 0.023766 | 1503.77ms | 65103 | 4890 | 15928.6 | 7594.14 | 0.160237 | 0.626637 | 2.92401 | 0.327113 | 0.000811045 | 5.73576e-06 | 1.89412e-06 | 2(Loss) | true |
