
----
### Uint64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Uint64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Uint64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1694.59 | 0.0343078 | 71.8916ms | 1213 | 320 | 17.552 | 682.647 | 0.135227 | 1.40684 | 1(Win) | true |
| simdjson (reflection) | 346.275 | 0.126107 | 338.855ms | 1213 | 4890 | 86789 | 3340.71 | 0.00843717 | 7.09523 | 2(Loss) | true |
| Glaze | 301.824 | 0.0794958 | 401.164ms | 1213 | 40 | 371.333 | 3832.72 | 0.0250102 | 8.14872 | 3(Loss) | true |
