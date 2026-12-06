
----
### Marine IK Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 788.951 | 0.124281 | 7999.83ms | 1834197 | 40 | 3.03712e+08 | 2.21716e+06 | 0.15802 | 1(Win) | true |
| Jsonifier (two-stage) | 716.038 | 0.0932425 | 8701.49ms | 1834197 | 80 | 4.15085e+08 | 2.44292e+06 | 0.195907 | 2(Loss) | true |
| Glaze | 539.619 | 0.0534614 | 5422.66ms | 1834197 | 80 | 2.40264e+08 | 3.24159e+06 | 0.103609 | 3(Loss) | true |
| simdjson (ondemand) | 443.538 | 0.587999 | 6230.2ms | 1834197 | 80 | 4.30204e+10 | 3.94381e+06 | 4.72399 | 4(Loss) | true |
