
----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1300.52 | 0.0247251 | 4657.23ms | 53331 | 4890 | 457206 | 39107.8 | 0.0268874 | 3.91499 | 13.6447 | 2.70344 | 0.0119885 | 9.07133e-05 | 6.64906e-05 | 1(Win) | true |
| simdjson (ondemand) | 991.695 | 0.0313887 | 5884.04ms | 53331 | 4890 | 1.26724e+06 | 51286.3 | 0.111466 | 5.11756 | 18.7845 | 3.48293 | 0.020607 | 0.000216317 | 0.000154455 | 2(Loss) | true |
