
----
### Instruments Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 39222.9 | 0.0738865 | 560.635ms | 213963 | 40 | 591.003 | 5202.35 | 0.0747015 | 0.0628199 | 1(Win) | true |
| Glaze | 3774.11 | 0.15173 | 5505.92ms | 213963 | 320 | 2.15349e+06 | 54066 | 0.0851189 | 0.655662 | 2(Loss) | true |
| simdjson (reflection) | 542.215 | 0.188437 | 9670.82ms | 213963 | 40 | 2.01152e+07 | 376328 | 0.0952183 | 4.56565 | 3(Loss) | true |
