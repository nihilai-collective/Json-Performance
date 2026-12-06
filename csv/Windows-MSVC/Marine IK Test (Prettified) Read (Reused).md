
----
### Marine IK Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2134.99 | 0.352315 | 5572.21ms | 7351818 | 40 | 5.35453e+09 | 3.28398e+06 | 0.106946 | 1.15959 | 1(Win) | true |
| Jsonifier | 2035.37 | 0.209753 | 5764.36ms | 7351818 | 30 | 1.56617e+09 | 3.44469e+06 | 1.50552 | 1.21638 | 2(Loss) | true |
| simdjson (ondemand) | 775.411 | 0.940593 | 6370.38ms | 7351818 | 40 | 2.89327e+11 | 9.04196e+06 | 1.09498 | 3.19287 | 3(Loss) | true |
| Glaze | 629.565 | 1.37622 | 8060.33ms | 7351818 | 30 | 7.04707e+11 | 1.11366e+07 | 0.0210161 | 3.93254 | 4(Loss) | true |
