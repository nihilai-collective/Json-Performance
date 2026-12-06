
----
### Apache Builds Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2913.38 | 0.0564325 | 4820.08ms | 124597 | 320 | 169523 | 40785.9 | 0.0620928 | 1.73345 | 7.64101 | 1.34992 | 0.00368892 | 3.33575e-06 | 9.02911e-07 | 1(Win) | true |
| simdjson (ondemand) | 2381.71 | 0.0178908 | 5743.08ms | 124597 | 4890 | 389588 | 49890.5 | 0.129314 | 2.13472 | 8.35516 | 1.43671 | 0.00703873 | 7.78132e-06 | 4.13603e-06 | 2(Loss) | true |
