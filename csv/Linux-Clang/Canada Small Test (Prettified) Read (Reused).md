
----
### Canada Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) STATISTICAL TIE | 2218.71 | 0.211688 | 579.69ms | 11579 | 1280 | 142083 | 4977.04 | 0.0793175 | 1.11004 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 2206.58 | 0.228996 | 591.208ms | 11579 | 640 | 84049.7 | 5004.39 | 0.0234537 | 1.11629 | 1(Tie) | true |
| simdjson (ondemand) | 1973.8 | 0.129663 | 668.15ms | 11579 | 30 | 1578.66 | 5594.6 | 0.0131062 | 1.24816 | 3(Loss) | true |
| Glaze | 1806.15 | 0.270409 | 697.852ms | 11579 | 320 | 87463.7 | 6113.89 | 0.0054688 | 1.3647 | 4(Loss) | true |
