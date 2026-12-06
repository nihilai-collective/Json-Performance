
----
### Double Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Double%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Double%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Glaze | 974.224 | 3.74237 | 192.022ms | 1811 | 40 | 176065 | 1772.8 | 0.362319 | 1(Win) | true |
| Jsonifier | 877.906 | 0.623308 | 188.495ms | 1811 | 2560 | 384934 | 1967.3 | 1.12573 | 2(Loss) | true |
| simdjson (ondemand) | 313.882 | 0.219035 | 600.135ms | 1811 | 2560 | 371855 | 5502.4 | 0.904081 | 3(Loss) | true |
| simdjson (reflection) | 276.496 | 1.25207 | 667.574ms | 1811 | 40 | 244668 | 6246.4 | 0.947226 | 4(Loss) | true |
