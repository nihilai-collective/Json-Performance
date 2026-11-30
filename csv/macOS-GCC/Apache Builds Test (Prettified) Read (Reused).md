
----
### Apache Builds Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1766.14 | 0.287538 | 9010.3ms | 124597 | 1280 | 4.79032e+07 | 67279.4 | 0.0526441 | 1(Win) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1712.27 | 0.132521 | 9256.21ms | 124597 | 4890 | 4.13573e+07 | 69396.3 | 0.2171 | 2(Tie) | true |
| Glaze STATISTICAL TIE | 1703.38 | 0.251498 | 9216.66ms | 124597 | 640 | 1.96989e+07 | 69758.4 | 0.289835 | 2(Tie) | true |
| simdjson (reflection) | 1340.31 | 0.30427 | 5793.42ms | 124597 | 640 | 4.65698e+07 | 88654.8 | 0.399083 | 4(Loss) | true |
| simdjson (ondemand) | 1278.98 | 0.37755 | 5938.99ms | 124597 | 640 | 7.87439e+07 | 92906 | 0.351375 | 5(Loss) | true |
