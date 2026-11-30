
----
### Instruments Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 16639.4 | 0.292751 | 1199.5ms | 213963 | 2560 | 3.29941e+06 | 12263.1 | 0.566672 | 1(Win) | true |
| Glaze | 2402.73 | 0.474469 | 5240.17ms | 213963 | 80 | 1.2989e+07 | 84924.8 | 1.18773 | 2(Loss) | true |
| simdjson (reflection) | 301.065 | 0.559605 | 8419.3ms | 213963 | 320 | 4.60331e+09 | 677763 | 0.280372 | 3(Loss) | true |
