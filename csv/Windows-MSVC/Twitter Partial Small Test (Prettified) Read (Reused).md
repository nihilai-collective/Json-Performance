
----
### Twitter Partial Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) STATISTICAL TIE | 6486.8 | 0.53275 | 61.6963ms | 3808 | 640 | 5693.25 | 559.844 | 0.0279174 | 0.36059 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 6441.94 | 0.428524 | 61.6203ms | 3808 | 4890 | 28537.8 | 563.742 | 0.75778 | 0.362077 | 1(Tie) | true |
| simdjson (ondemand) | 3800.23 | 0.291086 | 101.364ms | 3808 | 320 | 2476.1 | 955.625 | 0.130976 | 0.629858 | 3(Loss) | true |
| Glaze | 3044.96 | 0.243179 | 126.074ms | 3808 | 1280 | 10767 | 1192.66 | 0.0524315 | 0.791643 | 4(Loss) | true |
