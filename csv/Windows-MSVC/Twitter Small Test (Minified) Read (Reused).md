
----
### Twitter Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2297.42 | 0.0922611 | 140.415ms | 2889 | 4890 | 5986.34 | 1199.24 | 0.43717 | 1.30215 | 1(Win) | true |
| Glaze | 2025.62 | 0.144235 | 157.077ms | 2889 | 640 | 2463.2 | 1360.16 | 0.673209 | 1.47927 | 2(Loss) | true |
| Jsonifier (two-stage) | 1679.18 | 0.191904 | 185.373ms | 2889 | 1280 | 12690.6 | 1640.78 | 0.143048 | 1.78997 | 3(Loss) | true |
| simdjson (ondemand) | 1588.56 | 0.108333 | 190.084ms | 2889 | 640 | 2259.39 | 1734.38 | 0.21575 | 1.89391 | 4(Loss) | true |
