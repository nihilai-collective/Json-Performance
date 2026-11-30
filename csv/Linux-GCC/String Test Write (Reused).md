
----
### String Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 5571.88 | 0.140776 | 81.6691ms | 4215 | 30 | 30.9437 | 721.433 | 0.00462065 | 0.427861 | 1(Win) | true |
| simdjson (reflection) | 4038.87 | 0.0607119 | 109.011ms | 4215 | 80 | 29.2087 | 995.263 | 0.0263819 | 0.595703 | 2(Loss) | true |
| Glaze | 2817.24 | 0.0665382 | 161.855ms | 4215 | 30 | 27.0402 | 1426.83 | 0.28188 | 0.862317 | 3(Loss) | true |
