
----
### Discord Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2277.54 | 0.0532015 | 2817.56ms | 56369 | 4890 | 771089 | 23603.4 | 0.0641081 | 1.33307 | 1(Win) | true |
| Glaze | 1881.3 | 0.0548955 | 3330.8ms | 56369 | 4890 | 1.20322e+06 | 28574.7 | 0.123644 | 1.61419 | 2(Loss) | true |
| Jsonifier (two-stage) | 1501.6 | 0.0465384 | 4158.29ms | 56369 | 1280 | 355309 | 35800.3 | 0.128587 | 2.02264 | 3(Loss) | true |
| simdjson (ondemand) | 1030.12 | 0.0620806 | 5667.81ms | 56369 | 1280 | 1.34346e+06 | 52185.7 | 0.0600681 | 2.94895 | 4(Loss) | true |
