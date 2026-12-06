
----
### Random Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1951.83 | 0.137441 | 7724.31ms | 461466 | 320 | 3.07313e+07 | 225475 | 0.254073 | 1.26834 | 1(Win) | true |
| Jsonifier (two-stage) | 1893.57 | 0.196986 | 7811.02ms | 461466 | 40 | 8.38389e+06 | 232412 | 0.151326 | 1.30733 | 2(Loss) | true |
| Glaze | 1324.1 | 0.189373 | 5138.11ms | 461466 | 30 | 1.18849e+07 | 332368 | 0.134769 | 1.86969 | 3(Loss) | true |
| simdjson (ondemand) | 976.559 | 0.118813 | 6705.45ms | 461466 | 80 | 2.29351e+07 | 450652 | 0.739137 | 2.53509 | 4(Loss) | true |
