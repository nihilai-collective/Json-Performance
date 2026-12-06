
----
### Google Maps Response Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2813.54 | 0.0601261 | 889.857ms | 25388 | 30 | 803.155 | 8605.5 | 0.0631778 | 1(Win) | true |
| Jsonifier (two-stage) | 2420.85 | 0.013998 | 1103.36ms | 25388 | 30 | 58.8 | 10001.4 | 0 | 2(Loss) | true |
| Glaze | 1840.77 | 0.0759191 | 1365.97ms | 25388 | 160 | 15954.3 | 13153.1 | 0.134767 | 3(Loss) | true |
| simdjson (ondemand) | 1712.05 | 0.0694475 | 1436.72ms | 25388 | 4890 | 471677 | 14142 | 0.109703 | 4(Loss) | true |
