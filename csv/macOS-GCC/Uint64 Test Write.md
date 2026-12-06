
----
### Uint64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Uint64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Uint64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 868.278 | 0.755374 | 136.719ms | 1213 | 2560 | 259280 | 1332.3 | 2.03676 | 1(Win) | true |
| simdjson (reflection) | 230.11 | 1.11043 | 506.199ms | 1213 | 320 | 997205 | 5027.2 | 3.25337 | 2(Loss) | true |
| Glaze | 145.882 | 0.337112 | 781.359ms | 1213 | 4890 | 3.49444e+06 | 7929.77 | 1.85045 | 3(Loss) | true |
