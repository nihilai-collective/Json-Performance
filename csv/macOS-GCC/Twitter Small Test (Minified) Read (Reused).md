
----
### Twitter Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2724.65 | 0.883522 | 130.906ms | 2889 | 40 | 3192.78 | 1011.2 | 0.423729 | 1(Win) | true |
| Jsonifier (two-stage) | 2312.71 | 0.5107 | 135.715ms | 2889 | 4890 | 181007 | 1191.32 | 0.665709 | 2(Loss) | true |
| Glaze | 1914.79 | 0.703444 | 155.765ms | 2889 | 4890 | 500981 | 1438.89 | 1.80328 | 3(Loss) | true |
| simdjson (reflection) | 1409.88 | 0.357125 | 210.886ms | 2889 | 4890 | 238167 | 1954.19 | 0.441287 | 4(Loss) | true |
| simdjson (ondemand) | 1128.89 | 0.61186 | 258.847ms | 2889 | 1280 | 285435 | 2440.6 | 0.718059 | 5(Loss) | true |
