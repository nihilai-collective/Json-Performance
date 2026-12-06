
----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 2098.38 | 0.0581291 | 5045.01ms | 7351818 | 80 | 3.01786e+08 | 3.34127e+06 | 0.0936316 | 1(Win) | true |
| Jsonifier | 2036.64 | 0.352654 | 5168.32ms | 7351818 | 80 | 1.17909e+10 | 3.44255e+06 | 0.464771 | 2(Loss) | true |
| Glaze | 1545.26 | 0.073801 | 6881.26ms | 7351818 | 30 | 3.36382e+08 | 4.53726e+06 | 0.108976 | 3(Loss) | true |
| simdjson (ondemand) | 1503.5 | 0.0984167 | 7104.36ms | 7351818 | 30 | 6.31894e+08 | 4.66329e+06 | 0.124338 | 4(Loss) | true |
