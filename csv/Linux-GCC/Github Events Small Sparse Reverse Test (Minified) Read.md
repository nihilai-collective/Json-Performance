
----
### Github Events Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3417.37 | 0.125923 | 761.851ms | 1691 | 640 | 225.992 | 471.902 | 0.291515 | 1.63201 | 6.49911 | 1.16854 | 0.000780788 | 4.80485e-05 | 9.24009e-06 | 1(Win) | true |
| simdjson (ondemand) | 2551.69 | 0.0529553 | 778.613ms | 1691 | 4890 | 547.723 | 631.999 | 0.00407076 | 2.12556 | 8.46659 | 1.4453 | 0.000593543 | 6.04669e-05 | 2.22518e-05 | 2(Loss) | true |
