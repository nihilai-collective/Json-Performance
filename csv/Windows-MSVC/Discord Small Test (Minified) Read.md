
----
### Discord Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1036.4 | 0.236671 | 457.18ms | 4857 | 4890 | 547114 | 4469.3 | 0.305262 | 2.37128 | 1(Win) | true |
| Jsonifier (two-stage) | 837.246 | 0.509304 | 572.808ms | 4857 | 1280 | 1.01623e+06 | 5532.42 | 0.435412 | 2.93937 | 2(Loss) | true |
| Glaze | 754.435 | 0.267378 | 621.977ms | 4857 | 2560 | 689898 | 6139.69 | 0.0101807 | 3.26257 | 3(Loss) | true |
| simdjson (ondemand) | 637.92 | 0.472628 | 739.659ms | 4857 | 640 | 753742 | 7261.09 | 0.330325 | 3.86663 | 4(Loss) | true |
