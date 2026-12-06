
----
### Twitter Partial Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 5482.39 | 0.0112243 | 8422.54ms | 466906 | 30 | 2493.21 | 81219.4 | 0.0563401 | 1(Win) | true |
| Jsonifier | 5384.76 | 0.102565 | 8476.01ms | 466906 | 2560 | 1.84149e+07 | 82692 | 0.0620651 | 2(Loss) | true |
| simdjson (ondemand) | 4179.41 | 0.168382 | 5604.7ms | 466906 | 320 | 1.02984e+07 | 106540 | 0.262093 | 3(Loss) | true |
| Glaze | 2322.65 | 0.145163 | 10020.2ms | 466906 | 320 | 2.4783e+07 | 191711 | 0.0713041 | 4(Loss) | true |
