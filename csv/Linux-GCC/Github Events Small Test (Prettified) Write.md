
----
### Github Events Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 17806.6 | 0.146741 | 17.7991ms | 2866 | 640 | 32.4695 | 153.495 | 0.362682 | 0.114746 | 1(Win) | true |
| Glaze | 4711.15 | 0.0916706 | 60.5999ms | 2866 | 320 | 90.5127 | 580.163 | 0.07858 | 0.500909 | 2(Loss) | true |
| simdjson (reflection) | 603.309 | 0.121873 | 453.157ms | 2866 | 4890 | 149071 | 4530.4 | 0.0807293 | 4.08017 | 3(Loss) | true |
