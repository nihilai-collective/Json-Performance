
----
### Google Maps Response Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 3676.12 | 0.398343 | 748.638ms | 25388 | 320 | 220263 | 6586.26 | 0.9834 | 0.670719 | 1(Win) | true |
| Jsonifier | 3499.4 | 0.0309045 | 745.656ms | 25388 | 80 | 365.766 | 6918.86 | 0.125358 | 0.7049 | 2(Loss) | true |
| Glaze | 2543.66 | 0.0405513 | 1021.85ms | 25388 | 40 | 595.948 | 9518.52 | 0.173133 | 0.970568 | 3(Loss) | true |
| simdjson (ondemand) | 2126 | 0.195635 | 1226.56ms | 25388 | 640 | 317688 | 11388.5 | 0.0432643 | 1.16165 | 4(Loss) | true |
