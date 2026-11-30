
----
### Apache Builds Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1471.91 | 0.0708334 | 7870.89ms | 94653 | 640 | 1.2077e+06 | 61327 | 0.0517474 | 2.06396 | 1(Win) | true |
| Glaze | 1399.53 | 0.035904 | 8212.87ms | 94653 | 4890 | 2.62239e+06 | 64498.7 | 0.111198 | 2.17086 | 2(Loss) | true |
| Jsonifier (two-stage) | 1240.89 | 0.0360912 | 8985.36ms | 94653 | 2560 | 1.76459e+06 | 72744.6 | 0.169813 | 2.4484 | 3(Loss) | true |
| simdjson (ondemand) | 1096.68 | 0.230246 | 5008.56ms | 94653 | 30 | 1.07748e+06 | 82310 | 0.0202528 | 2.77081 | 4(Loss) | true |
