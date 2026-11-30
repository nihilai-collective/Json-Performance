
----
### Instruments Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3060.84 | 0.0723401 | 5985.45ms | 183677 | 320 | 548450 | 57228.8 | 0.0327525 | 0.992558 | 1(Win) | true |
| Jsonifier (two-stage) | 2736.41 | 0.0337434 | 6666.53ms | 183677 | 4890 | 2.28157e+06 | 64013.8 | 0.112246 | 1.11032 | 2(Loss) | true |
| Glaze | 2191.67 | 0.0456146 | 8257.13ms | 183677 | 2560 | 3.40258e+06 | 79924.5 | 0.0754209 | 1.38637 | 3(Loss) | true |
| simdjson (ondemand) | 1674.69 | 0.0570239 | 5495.15ms | 183677 | 2560 | 9.10743e+06 | 104597 | 0.17838 | 1.81445 | 4(Loss) | true |
