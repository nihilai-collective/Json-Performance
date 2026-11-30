
----
### Twitter Partial Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) STATISTICAL TIE | 5825.26 | 0.216822 | 52.8634ms | 2889 | 2560 | 2692.24 | 472.969 | 0.248385 | 0.397659 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 5762.44 | 0.685692 | 53.4387ms | 2889 | 160 | 1719.73 | 478.125 | 0.390625 | 0.402947 | 1(Tie) | true |
| simdjson (ondemand) | 3145.11 | 0.136291 | 93.4507ms | 2889 | 1280 | 1824.61 | 876.016 | 0.346605 | 0.760982 | 3(Loss) | true |
| Glaze | 2811.39 | 0.232948 | 104.284ms | 2889 | 320 | 1667.71 | 980 | 0.317864 | 0.853752 | 4(Loss) | true |
