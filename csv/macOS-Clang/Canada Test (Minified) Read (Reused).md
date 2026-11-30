
----
### Canada Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 738.364 | 0.694183 | 5430.02ms | 2251027 | 80 | 3.25881e+10 | 2.90744e+06 | 1.18767 | 1(Win) | true |
| Jsonifier (two-stage) | 646.94 | 0.898738 | 5941.98ms | 2251027 | 30 | 2.66822e+10 | 3.31831e+06 | 0.58731 | 2(Loss) | true |
| Glaze | 561.986 | 1.21675 | 6608.31ms | 2251027 | 30 | 6.48083e+10 | 3.81993e+06 | 0.115454 | 3(Loss) | true |
| simdjson (ondemand) | 506.35 | 0.68014 | 7449.86ms | 2251027 | 40 | 3.32595e+10 | 4.23965e+06 | 0.648965 | 4(Loss) | true |
