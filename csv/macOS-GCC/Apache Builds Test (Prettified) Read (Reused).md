
----
### Apache Builds Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Glaze | 1903.38 | 0.131136 | 8695.59ms | 124597 | 640 | 4.28934e+06 | 62428.4 | 0.105609 | 1(Win) | true |
| Jsonifier | 1853.73 | 0.131392 | 8809.78ms | 124597 | 4890 | 3.4687e+07 | 64100.5 | 0.2788 | 2(Loss) | true |
| Jsonifier (two-stage) | 1675.42 | 0.221834 | 8973.74ms | 124597 | 4890 | 1.2104e+08 | 70922.4 | 0.348648 | 3(Loss) | true |
| simdjson (reflection) | 1391.14 | 0.277523 | 5658.37ms | 124597 | 1280 | 7.19256e+07 | 85415.8 | 1.08554 | 4(Loss) | true |
| simdjson (ondemand) | 1359.79 | 0.196804 | 5794.14ms | 124597 | 2560 | 7.57151e+07 | 87385 | 1.31854 | 5(Loss) | true |
