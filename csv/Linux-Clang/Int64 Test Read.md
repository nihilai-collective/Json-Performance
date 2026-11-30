
----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1487.5 | 0.129238 | 88.7532ms | 1313 | 40 | 47.3436 | 841.8 | 0.0593613 | 1.61034 | 1(Win) | true |
| Glaze | 895.391 | 0.0731108 | 144.211ms | 1313 | 30 | 31.3609 | 1398.47 | 0.0428857 | 2.70952 | 2(Loss) | true |
| simdjson (ondemand) | 319.04 | 0.0395049 | 394.379ms | 1313 | 80 | 192.323 | 3924.82 | 0.943251 | 7.70318 | 3(Loss) | true |
