
----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1585.82 | 0.316279 | 683.158ms | 11812 | 2560 | 1.29217e+06 | 7103.45 | 0.220984 | 1(Win) | true |
| Jsonifier (two-stage) | 1360.62 | 0.15684 | 916.04ms | 11812 | 30 | 5058.35 | 8279.17 | 0.88097 | 2(Loss) | true |
| Glaze | 829.404 | 0.712902 | 1315.34ms | 11812 | 1280 | 1.20001e+07 | 13581.8 | 0.41563 | 3(Loss) | true |
| simdjson (ondemand) | 754.721 | 0.170983 | 1543.01ms | 11812 | 4890 | 3.18487e+06 | 14925.8 | 1.49519 | 4(Loss) | true |
