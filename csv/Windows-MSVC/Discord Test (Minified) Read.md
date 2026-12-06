
----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1097.82 | 0.170924 | 4963.36ms | 56369 | 1280 | 8.96673e+06 | 48967.6 | 0.148952 | 2.25373 | 1(Win) | true |
| Jsonifier (two-stage) | 876.411 | 0.280743 | 6105.95ms | 56369 | 320 | 9.48927e+06 | 61338.4 | 0.633177 | 2.82316 | 2(Loss) | true |
| Glaze | 823.143 | 0.10048 | 6587.04ms | 56369 | 4890 | 2.1057e+07 | 65307.8 | 0.709665 | 3.00627 | 3(Loss) | true |
| simdjson (ondemand) | 691.3 | 0.396018 | 7844.94ms | 56369 | 160 | 1.51739e+07 | 77763.1 | 0.290903 | 3.58 | 4(Loss) | true |
