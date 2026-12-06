
----
### Marine IK Reverse Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1297.65 | 1.12365 | 8316.22ms | 1922245 | 30 | 7.55937e+09 | 1.4127e+06 | 0.467287 | 1(Win) | true |
| simdjson (reflection) | 1062.42 | 0.539552 | 5060.39ms | 1922245 | 80 | 6.93394e+09 | 1.72549e+06 | 2.20884 | 2(Loss) | true |
| Glaze | 725.952 | 0.972576 | 7272.01ms | 1833577 | 80 | 4.39056e+10 | 2.40875e+06 | 1.08072 | 3(Loss) | true |
