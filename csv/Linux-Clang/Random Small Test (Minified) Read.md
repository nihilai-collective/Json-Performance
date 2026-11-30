
----
### Random Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1564.29 | 0.0927394 | 1052.18ms | 5094 | 1280 | 10617.5 | 3105.57 | 0.0266226 | 3.2755 | 11.0045 | 2.13231 | 0.0151046 | 4.46297e-05 | 7.05487e-06 | 1(Win) | true |
| Jsonifier (two-stage) | 1426.74 | 0.154055 | 1081.73ms | 5094 | 4890 | 134552 | 3404.98 | 0.0557539 | 3.56679 | 15.9515 | 2.64939 | 0.00190063 | 9.79138e-05 | 3.91414e-05 | 2(Loss) | true |
| Glaze | 1278.02 | 0.226637 | 1124.76ms | 5094 | 160 | 11874.8 | 3801.22 | 0.347198 | 3.99906 | 16.6482 | 3.20966 | 0.00414826 | 7.23891e-05 | 1.59501e-05 | 3(Loss) | true |
| simdjson (ondemand) | 837.979 | 0.0822472 | 1321.24ms | 5094 | 4890 | 111174 | 5797.3 | 0.174223 | 6.06925 | 22.7273 | 3.80075 | 0.00538024 | 0.000101928 | 4.10684e-05 | 4(Loss) | true |
