
----
### Apache Builds Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 15597.3 | 0.0675624 | 18.6892ms | 2632 | 1280 | 15.1319 | 160.93 | 0.0873066 | 0.132589 | 1(Win) | true |
| simdjson (reflection) | 9857.97 | 0.0772641 | 28.2481ms | 2632 | 640 | 24.7703 | 254.623 | 0.0620172 | 0.224659 | 2(Loss) | true |
| Glaze | 4813.58 | 0.0585251 | 55.1085ms | 2632 | 320 | 29.8037 | 521.456 | 0.124496 | 0.487371 | 3(Loss) | true |
