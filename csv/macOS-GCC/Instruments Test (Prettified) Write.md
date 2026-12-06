
----
### Instruments Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 18373 | 0.0978824 | 1119.88ms | 213963 | 2560 | 302527 | 11106 | 0.019813 | 1(Win) | true |
| Glaze | 2438.84 | 0.0640283 | 8475.99ms | 213963 | 2560 | 7.34673e+06 | 83667.2 | 0.11032 | 2(Loss) | true |
| simdjson (reflection) | 353.411 | 0.321881 | 7841.65ms | 213963 | 40 | 1.38156e+08 | 577376 | 0.152832 | 3(Loss) | true |
