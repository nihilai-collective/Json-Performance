
----
### Marine IK Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 732.641 | 0.187856 | 8744.76ms | 1834197 | 30 | 6.03504e+08 | 2.38756e+06 | 0.545959 | 3.37926 | 1(Win) | true |
| Jsonifier (two-stage) | 652.247 | 0.433582 | 9467.31ms | 1834197 | 80 | 1.08168e+10 | 2.68185e+06 | 1.84499 | 3.79577 | 2(Loss) | true |
| simdjson (ondemand) | 222.239 | 0.282616 | 5991.51ms | 1834197 | 30 | 1.48445e+10 | 7.87091e+06 | 0.360156 | 11.1403 | 3(Loss) | true |
| Glaze | 186.755 | 0.647105 | 6979.99ms | 1834197 | 40 | 1.46947e+11 | 9.36645e+06 | 0.326156 | 13.257 | 4(Loss) | true |
