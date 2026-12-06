
----
### Canada Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 862.759 | 0.174392 | 624.79ms | 4630 | 2560 | 203928 | 5117.9 | 0.339176 | 1(Win) | true |
| Jsonifier (two-stage) | 733.523 | 0.129724 | 715.102ms | 4630 | 2560 | 156106 | 6019.6 | 0.103103 | 2(Loss) | true |
| simdjson (reflection) | 683.791 | 0.256603 | 758.968ms | 4630 | 1280 | 351437 | 6457.4 | 0.126825 | 3(Loss) | true |
| Glaze | 619.669 | 0.341851 | 825.044ms | 4630 | 320 | 189874 | 7125.6 | 0.0561672 | 4(Loss) | true |
| simdjson (ondemand) | 544.459 | 0.080973 | 921.984ms | 4630 | 4890 | 210874 | 8109.91 | 0.0606104 | 5(Loss) | true |
