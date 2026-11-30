
----
### Marine IK Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1791.51 | 0.491518 | 6685.1ms | 1922245 | 160 | 4.04743e+09 | 1.02327e+06 | 0.313458 | 1(Win) | true |
| simdjson (reflection) | 1322.01 | 0.268687 | 9139.98ms | 1922245 | 40 | 5.55269e+08 | 1.38668e+06 | 0.049821 | 2(Loss) | true |
| Glaze | 933.534 | 0.454411 | 5974.8ms | 1833577 | 160 | 1.15919e+10 | 1.87314e+06 | 0.142616 | 3(Loss) | true |
