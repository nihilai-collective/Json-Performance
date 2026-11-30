
----
### Discord Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1630.01 | 0.284823 | 284.219ms | 4857 | 4890 | 320344 | 2841.7 | 0.866244 | 1(Win) | true |
| Jsonifier (two-stage) | 1324.83 | 0.340373 | 353.23ms | 4857 | 2560 | 362550 | 3496.3 | 0.146082 | 2(Loss) | true |
| Glaze | 1232.18 | 0.518005 | 385.816ms | 4857 | 640 | 242683 | 3759.2 | 0.384533 | 3(Loss) | true |
| simdjson (reflection) | 1035.41 | 1.31148 | 516.906ms | 4857 | 80 | 275376 | 4473.6 | 1.15774 | 4(Loss) | true |
| simdjson (ondemand) | 967.579 | 0.981264 | 558.967ms | 4857 | 80 | 176532 | 4787.2 | 0.268097 | 5(Loss) | true |
