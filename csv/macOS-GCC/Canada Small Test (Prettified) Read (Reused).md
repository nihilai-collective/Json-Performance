
----
### Canada Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1745.23 | 0.127299 | 775.559ms | 11579 | 4890 | 317244 | 6327.28 | 0.361384 | 1(Win) | true |
| Jsonifier (two-stage) | 1658.61 | 0.126171 | 813.698ms | 11579 | 4890 | 345050 | 6657.73 | 0.31835 | 2(Loss) | true |
| simdjson (reflection) | 1464.34 | 0.248027 | 833.51ms | 11579 | 2560 | 895563 | 7541 | 0.572227 | 3(Loss) | true |
| simdjson (ondemand) | 1249.22 | 0.288678 | 1001.18ms | 11579 | 640 | 416747 | 8839.6 | 0.0316857 | 4(Loss) | true |
| Glaze | 1215.5 | 0.254784 | 1028.64ms | 11579 | 160 | 85722.3 | 9084.8 | 0.0352361 | 5(Loss) | true |
