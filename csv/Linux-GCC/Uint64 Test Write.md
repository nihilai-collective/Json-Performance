
----
### Uint64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Uint64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Uint64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1659.05 | 0.0878943 | 72.1211ms | 1213 | 320 | 120.191 | 697.269 | 0.0250916 | 1.43308 | 1(Win) | true |
| simdjson (reflection) | 345.12 | 0.222339 | 341.81ms | 1213 | 4890 | 271595 | 3351.9 | 0.246836 | 7.11855 | 2(Loss) | true |
| Glaze | 286.51 | 0.0593694 | 411.575ms | 1213 | 40 | 229.84 | 4037.57 | 0.417437 | 8.58388 | 3(Loss) | true |
