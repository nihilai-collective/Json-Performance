
----
### Github Events Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2146.31 | 0.323905 | 94.5713ms | 1691 | 30 | 177.689 | 751.367 | 0.369579 | 1(Win) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1813.07 | 0.130056 | 110.06ms | 1691 | 320 | 428.225 | 889.466 | 0.484721 | 2(Tie) | true |
| Glaze STATISTICAL TIE | 1809.4 | 0.087888 | 106.487ms | 1691 | 1280 | 785.389 | 891.267 | 0.190726 | 2(Tie) | true |
| simdjson (ondemand) | 1194.36 | 0.136551 | 153.214ms | 1691 | 320 | 1087.81 | 1350.23 | 0.370052 | 4(Loss) | true |
