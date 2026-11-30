
----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) STATISTICAL TIE | 507.199 | 1.36325 | 5285.81ms | 1834197 | 40 | 8.84192e+10 | 3.4488e+06 | 1.61797 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 503.349 | 0.91041 | 5036.78ms | 1834197 | 30 | 3.00296e+10 | 3.47518e+06 | 3.71067 | 1(Tie) | true |
| Glaze | 381.917 | 0.756464 | 6905.44ms | 1834197 | 80 | 9.60331e+10 | 4.58012e+06 | 1.73444 | 3(Loss) | true |
| simdjson (ondemand) | 321.949 | 0.638327 | 7985.53ms | 1834197 | 80 | 9.62266e+10 | 5.43325e+06 | 4.16197 | 4(Loss) | true |
