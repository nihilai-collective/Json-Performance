
----
### Github Events Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier DID NOT CONVERGE | 11674.6 | 2.59479 | 26.8992ms | 2866 | 4890 | 180459 | 234.117 | 8.93933 | -(Win) | false |
| Glaze | 2416.22 | 2.36123 | 114.577ms | 2866 | 160 | 114150 | 1131.2 | 1.25698 | 2(Loss) | true |
| simdjson (reflection) | 395.759 | 0.108625 | 766.585ms | 2866 | 4890 | 275208 | 6906.29 | 1.04888 | 3(Loss) | true |
