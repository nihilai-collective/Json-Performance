
----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 870.329 | 0.558401 | 7092.56ms | 124597 | 1280 | 7.43963e+08 | 136529 | 0.499112 | 2.84371 | 1(Win) | true |
| Jsonifier STATISTICAL TIE | 838.769 | 1.37682 | 7300.15ms | 124597 | 320 | 1.2174e+09 | 141666 | 1.0384 | 2.95093 | 2(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 820.253 | 0.798883 | 7492.07ms | 124597 | 640 | 8.57168e+08 | 144864 | 1.2395 | 3.01748 | 2(Tie) | true |
| Glaze | 707.9 | 0.804627 | 8730.61ms | 124597 | 640 | 1.16746e+09 | 167856 | 0.58199 | 3.49659 | 4(Loss) | true |
