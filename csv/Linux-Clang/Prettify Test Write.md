
----
### Prettify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Prettify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Prettify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 5645.94 | 0.380467 | 5930.48ms | 699405 | 30 | 6.06095e+06 | 118139 | 0.117401 | 0.438402 | 1(Win) | true |
| Glaze | 3953.72 | 0.122675 | 8906.95ms | 699405 | 320 | 1.37059e+07 | 168703 | 0.177876 | 0.626059 | 2(Loss) | true |
| simdjson (ondemand) | 2521.95 | 0.158451 | 7589.4ms | 767297 | 40 | 8.4548e+06 | 290152 | 0.127987 | 0.98157 | 3(Loss) | true |
