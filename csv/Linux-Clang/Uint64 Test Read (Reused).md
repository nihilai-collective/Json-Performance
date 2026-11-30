
----
### Uint64 Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Uint64%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Uint64%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1647.79 | 0.142359 | 71.7414ms | 1213 | 30 | 29.9644 | 702.033 | 0.0379993 | 1.44037 | 1(Win) | true |
| Glaze | 961.407 | 0.0262155 | 124.941ms | 1213 | 320 | 31.8401 | 1203.24 | 0.0540498 | 2.51654 | 2(Loss) | true |
| simdjson (ondemand) | 294.705 | 0.236893 | 390.285ms | 1213 | 30 | 2594.01 | 3925.3 | 0.0254823 | 8.34012 | 3(Loss) | true |
