
----
### Twitter Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 14249.2 | 2.92068 | 22.6371ms | 2963 | 4890 | 164043 | 198.308 | 0.54745 | 1(Win) | true |
| simdjson (reflection) | 10310.6 | 2.3367 | 30.026ms | 2963 | 4890 | 200544 | 274.061 | 0.0223904 | 2(Loss) | true |
| Glaze | 4019.96 | 0.938534 | 74.3739ms | 2963 | 4890 | 212828 | 702.927 | 1.90807 | 3(Loss) | true |
