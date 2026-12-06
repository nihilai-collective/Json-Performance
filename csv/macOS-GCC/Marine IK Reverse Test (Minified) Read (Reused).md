
----
### Marine IK Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 755.402 | 0.217454 | 8277.07ms | 1834197 | 40 | 1.01422e+09 | 2.31562e+06 | 0.22869 | 1(Win) | true |
| Glaze | 593.282 | 0.24835 | 10285.6ms | 1834197 | 40 | 2.14467e+09 | 2.94839e+06 | 1.60263 | 2(Loss) | true |
| Jsonifier (two-stage) | 579.455 | 0.505198 | 5070.26ms | 1834197 | 30 | 6.97744e+09 | 3.01874e+06 | 0.559942 | 3(Loss) | true |
| simdjson (reflection) | 528.311 | 0.677529 | 5642.08ms | 1834197 | 30 | 1.50969e+10 | 3.31098e+06 | 0.603799 | 4(Loss) | true |
| simdjson (ondemand) | 474.951 | 0.697337 | 6156.38ms | 1834197 | 80 | 5.27678e+10 | 3.68296e+06 | 0.183406 | 5(Loss) | true |
