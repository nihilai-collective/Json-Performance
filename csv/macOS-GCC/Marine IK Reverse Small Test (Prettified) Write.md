
----
### Marine IK Reverse Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 10699.4 | 0.888296 | 223.318ms | 24893 | 640 | 248617 | 2218.8 | 0.307414 | 1(Win) | true |
| Glaze | 2976.18 | 0.584363 | 797.628ms | 24579 | 320 | 677840 | 7876 | 0.213762 | 2(Loss) | true |
| simdjson (reflection) | 293.109 | 0.200059 | 8622.28ms | 24893 | 2560 | 6.72132e+07 | 80993.2 | 0.312135 | 3(Loss) | true |
