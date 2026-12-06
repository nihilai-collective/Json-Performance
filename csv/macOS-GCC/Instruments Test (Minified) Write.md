
----
### Instruments Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 13632.4 | 0.272329 | 772.646ms | 108313 | 2560 | 1.09004e+06 | 7577.2 | 1.42693 | 1(Win) | true |
| simdjson (reflection) | 8388.85 | 0.385876 | 1224.21ms | 108313 | 1280 | 2.88975e+06 | 12313.4 | 2.74083 | 2(Loss) | true |
| Glaze | 1736.03 | 1.71656 | 5816.07ms | 108313 | 40 | 4.17276e+07 | 59500.8 | 1.58435 | 3(Loss) | true |
