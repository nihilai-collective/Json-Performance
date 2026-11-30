
----
### Marine IK Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 11108.4 | 0.342736 | 225.433ms | 24893 | 2560 | 137344 | 2137.1 | 0.266007 | 1(Win) | true |
| Glaze | 2698.1 | 0.293705 | 823.398ms | 24579 | 4890 | 3.18379e+06 | 8687.72 | 0.541826 | 2(Loss) | true |
| simdjson (reflection) | 325.953 | 0.149554 | 7913.02ms | 24893 | 30 | 355928 | 72832 | 0.0936439 | 3(Loss) | true |
