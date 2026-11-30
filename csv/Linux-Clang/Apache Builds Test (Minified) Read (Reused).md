
----
### Apache Builds Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2545.86 | 0.18849 | 4812.24ms | 94653 | 4890 | 2.18416e+07 | 35456.8 | 0.172331 | 0.971732 | 1(Win) | true |
| Jsonifier (two-stage) | 1912.48 | 0.0929094 | 6065.51ms | 94653 | 2560 | 4.92304e+06 | 47199.5 | 0.400706 | 1.29375 | 2(Loss) | true |
| Glaze | 1849.6 | 0.0850188 | 6200.81ms | 94653 | 1280 | 2.20371e+06 | 48804.2 | 0.270693 | 1.33779 | 3(Loss) | true |
| simdjson (ondemand) | 1332.48 | 0.139315 | 8061.73ms | 94653 | 640 | 5.70061e+06 | 67744.2 | 0.20992 | 1.85722 | 4(Loss) | true |
