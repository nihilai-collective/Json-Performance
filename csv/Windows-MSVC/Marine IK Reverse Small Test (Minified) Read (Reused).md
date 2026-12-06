
----
### Marine IK Reverse Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 418.413 | 0.29912 | 1211.09ms | 4604 | 80 | 78821.2 | 10493.8 | 0.202912 | 5.89913 | 1(Win) | true |
| Jsonifier (two-stage) | 383.286 | 0.353671 | 1314.89ms | 4604 | 640 | 1.05052e+06 | 11455.5 | 0.0122743 | 6.4418 | 2(Loss) | true |
| Glaze | 152.965 | 0.110805 | 3084.69ms | 4604 | 4890 | 4.94662e+06 | 28704 | 0.00659132 | 16.1682 | 3(Loss) | true |
| simdjson (ondemand) | 93.8353 | 0.251413 | 4793.2ms | 4604 | 640 | 8.85716e+06 | 46791.7 | 0.405354 | 26.3671 | 4(Loss) | true |
