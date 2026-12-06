
----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 746.682 | 0.0642975 | 9096.05ms | 2251027 | 30 | 1.02518e+08 | 2.87505e+06 | 0.0565329 | 1(Win) | true |
| Jsonifier (two-stage) | 665.331 | 0.0782085 | 10219.3ms | 2251027 | 40 | 2.54715e+08 | 3.22659e+06 | 0.134805 | 2(Loss) | true |
| Glaze | 600.787 | 0.0564933 | 5397.49ms | 2251027 | 80 | 3.2599e+08 | 3.57322e+06 | 0.761942 | 3(Loss) | true |
| simdjson (ondemand) | 538.822 | 0.0611534 | 6078.86ms | 2251027 | 30 | 1.78088e+08 | 3.98415e+06 | 0.0741624 | 4(Loss) | true |
