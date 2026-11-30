
----
### Discord Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2103.6 | 0.139374 | 225.213ms | 4857 | 30 | 282.547 | 2201.93 | 0.0952799 | 1.16162 | 1(Win) | true |
| Jsonifier (two-stage) | 1645.93 | 0.227063 | 283.13ms | 4857 | 4890 | 199670 | 2814.21 | 0.603116 | 1.48868 | 2(Loss) | true |
| Glaze | 1521.08 | 0.402714 | 306.727ms | 4857 | 640 | 96251.1 | 3045.2 | 0.0151388 | 1.61213 | 3(Loss) | true |
| simdjson (ondemand) | 752.84 | 0.0965486 | 627.695ms | 4857 | 30 | 1058.63 | 6152.7 | 0.141602 | 3.27306 | 4(Loss) | true |
