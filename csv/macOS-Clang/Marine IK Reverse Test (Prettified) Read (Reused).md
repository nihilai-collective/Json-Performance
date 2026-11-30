
----
### Marine IK Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 1901.47 | 0.694297 | 6300.93ms | 7351818 | 40 | 2.62156e+10 | 3.68727e+06 | 3.6843 | 1(Win) | true |
| Jsonifier | 1786.91 | 0.736033 | 6515.76ms | 7351818 | 30 | 2.50207e+10 | 3.92367e+06 | 0.352518 | 2(Loss) | true |
| Glaze STATISTICAL TIE | 1301.11 | 1.03211 | 8423.44ms | 7351818 | 40 | 1.2373e+11 | 5.38865e+06 | 1.1897 | 3(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 1299.44 | 0.757945 | 8888.89ms | 7351818 | 40 | 6.68976e+10 | 5.39557e+06 | 1.26107 | 3(Tie) | true |
