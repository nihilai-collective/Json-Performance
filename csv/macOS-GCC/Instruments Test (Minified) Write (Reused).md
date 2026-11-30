
----
### Instruments Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 10777 | 0.852717 | 944.531ms | 108313 | 320 | 2.1376e+06 | 9584.8 | 3.26668 | 1(Win) | true |
| simdjson (reflection) | 9715.02 | 0.861819 | 1211.6ms | 108313 | 30 | 251899 | 10632.5 | 0.32 | 2(Loss) | true |
| Glaze | 2050.99 | 1.4053 | 5631.56ms | 108313 | 30 | 1.50278e+07 | 50363.7 | 3.83533 | 3(Loss) | true |
