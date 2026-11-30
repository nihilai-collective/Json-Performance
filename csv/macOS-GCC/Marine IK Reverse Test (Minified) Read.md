
----
### Marine IK Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| simdjson (reflection) STATISTICAL TIE | 507.375 | 1.56184 | 10239ms | 1834197 | 30 | 8.69817e+10 | 3.4476e+06 | 0.135574 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 501.969 | 1.46447 | 5166.46ms | 1834197 | 30 | 7.81309e+10 | 3.48473e+06 | 1.86103 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 492.226 | 2.09881 | 5046.45ms | 1834197 | 30 | 1.66889e+11 | 3.55371e+06 | 0.307134 | 1(Tie) | true |
| Glaze | 472.929 | 1.53911 | 5422.93ms | 1834197 | 30 | 9.72211e+10 | 3.69871e+06 | 2.9795 | 4(Loss) | true |
| simdjson (ondemand) | 436.755 | 0.937832 | 5871.77ms | 1834197 | 80 | 1.12864e+11 | 4.00505e+06 | 0.505984 | 5(Loss) | true |
