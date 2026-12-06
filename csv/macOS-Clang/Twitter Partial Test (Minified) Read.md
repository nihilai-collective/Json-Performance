
----
### Twitter Partial Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) STATISTICAL TIE | 5348.41 | 0.0381204 | 8396.7ms | 466906 | 4890 | 4.9253e+06 | 83254 | 0.0186383 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 5342.92 | 0.0375215 | 8439.4ms | 466906 | 4890 | 4.78157e+06 | 83339.5 | 0.0777714 | 1(Tie) | true |
| simdjson (ondemand) | 4106.17 | 0.0683599 | 5635.68ms | 466906 | 1280 | 7.03392e+06 | 108441 | 0.0639331 | 3(Loss) | true |
| Glaze | 2296.92 | 0.0616188 | 10171.6ms | 466906 | 2560 | 3.65289e+07 | 193858 | 0.116148 | 4(Loss) | true |
