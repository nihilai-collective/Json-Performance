
----
### Github Events Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2208.69 | 0.263379 | 3574.47ms | 65103 | 320 | 1.75406e+06 | 28110.4 | 0.308307 | 1(Win) | true |
| Glaze | 2101.98 | 0.171679 | 3710.14ms | 65103 | 4890 | 1.25745e+07 | 29537.5 | 0.4245 | 2(Loss) | true |
| Jsonifier (two-stage) | 2019.8 | 0.881313 | 3898.97ms | 65103 | 80 | 5.87132e+06 | 30739.2 | 0.25047 | 3(Loss) | true |
| simdjson (ondemand) | 1632.42 | 0.186963 | 4562.12ms | 65103 | 2560 | 1.29447e+07 | 38033.8 | 0.0915814 | 4(Loss) | true |
| simdjson (reflection) | 1558.91 | 0.809764 | 4806.5ms | 65103 | 160 | 1.66417e+07 | 39827.2 | 0.296403 | 5(Loss) | true |
