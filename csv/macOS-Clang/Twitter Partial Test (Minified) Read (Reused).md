
----
### Twitter Partial Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) STATISTICAL TIE | 5458.33 | 0.0747462 | 8667.49ms | 466906 | 1280 | 4.75913e+06 | 81577.4 | 0.139593 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 5452.38 | 0.0400979 | 8611.29ms | 466906 | 4890 | 5.24372e+06 | 81666.4 | 0.0348025 | 1(Tie) | true |
| simdjson (ondemand) | 4177.43 | 0.0517055 | 5621.88ms | 466906 | 2560 | 7.77597e+06 | 106591 | 0.0273521 | 3(Loss) | true |
| Glaze | 2323.08 | 0.105292 | 5074.04ms | 466906 | 320 | 1.30339e+07 | 191675 | 0.0441226 | 4(Loss) | true |
