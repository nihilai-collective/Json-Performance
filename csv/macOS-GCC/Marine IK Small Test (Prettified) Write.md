
----
### Marine IK Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 8874.03 | 0.836692 | 315.843ms | 24893 | 640 | 320644 | 2675.2 | 0.238663 | 1(Win) | true |
| Glaze | 3333.64 | 0.6469 | 723.118ms | 24579 | 30 | 62070.9 | 7031.47 | 0.483092 | 2(Loss) | true |
| simdjson (reflection) | 322.313 | 0.0808065 | 7768.25ms | 24893 | 4890 | 1.73221e+07 | 73654.4 | 1.06884 | 3(Loss) | true |
