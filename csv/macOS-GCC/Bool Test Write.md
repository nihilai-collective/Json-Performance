
----
### Bool Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Bool%20Test%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Bool%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1917.95 | 4.39554 | 51.1921ms | 905 | 640 | 250397 | 450 | 0.626118 | 1(Win) | true |
| simdjson (reflection) DID NOT CONVERGE | 183.01 | 0.936776 | 416.622ms | 905 | 320 | 624553 | 4716 | 7.18182 | -(Loss) | false |
| Glaze | 125.309 | 0.413156 | 729.642ms | 905 | 640 | 518256 | 6887.6 | 0.410642 | 3(Loss) | true |
