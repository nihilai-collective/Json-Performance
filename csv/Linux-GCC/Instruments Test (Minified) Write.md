
----
### Instruments Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 18719.8 | 0.0237657 | 1292.88ms | 108313 | 4890 | 8409.52 | 5517.98 | 0.0182519 | 0.271511 | 1.16422 | 0.150028 | 5.35353e-05 | 4.12914e-06 | 1.28575e-06 | 1(Win) | true |
| simdjson (reflection) | 16200.8 | 0.0610538 | 1378.93ms | 108313 | 160 | 2424.58 | 6375.95 | 0.0272434 | 0.314161 | 1.45084 | 0.155845 | 7.80146e-05 | 2.65434e-06 | 1.15406e-07 | 2(Loss) | true |
| Glaze | 5460.49 | 0.125563 | 2630.51ms | 108313 | 640 | 361080 | 18916.9 | 0.0450701 | 0.924952 | 3.01672 | 0.397109 | 0.000263718 | 3.50547e-06 | 1.06751e-06 | 3(Loss) | true |
