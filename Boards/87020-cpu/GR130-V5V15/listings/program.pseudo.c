/* made by Tools/m8051lift.py, see there for the notation */

/* 00000 */
void sub_0000(R0)
{
  P1.4 = 0;
  P1.5 = 0;
  x[R0] = 0xD5;
  P1.4 = 1;
  P1.5 = 1;
  goto L1B5A;
  while (1) {
    hw_init();
    version_w = 0;
    serial_no_w = 0;
    x3E7D_l = 0x051AFE02;
    x3E81_l = 0x1F65021F;
    x3E85 = 0x51;
    sub_EBA2(c:cFF50);
    x2209_w = 0;
    batt_on = 0;
    lcd_clear_text();
    gfx_clear();
    gfx_pos(1, 1);
    gfx_bitmap(DPH1DPL1, c:cB226);
    gfx_pos(3, 6);
    gfx_bitmap(DPH1DPL1, c:cB2EC);
    gfx_show();
    text_pos(0, 0x0C);
    print(" Version        ");
    text_pos(0x0A, 0x0C);
    sprintf(&text_buf, "%2u.%02u", version_w / 0x0064, version_w - version_w / 0x0064 * 0x0064);
    print(&text_buf);
    text_pos(0, 0x0E);
    print(" Serial #      ");
    text_pos(0x0A, 0x0E);
    t1 = sprintf(&text_buf, "%5u", serial_no_w);
    print(&text_buf);
    battery_measure();
    R5 = BYTE2(t1);
    if ((0x27 < battery)) {
      power_bit(2);
    }
    key_flush();
    sel_ram();
    j_w = 0;
    while (1) {
      if (i >= 0x0B) break;
      if (x[0x2100 + i] != c[0xB071 + i]) {
        j = 1;
      }
      i++;
    }
    if (x1F95 == version) {
      if (x1F96 == x1F66) {
        A = x1F8C ^ serial_no;
        if (x1F8C == serial_no) {
          A = x1F8D ^ x1F52;
        }
        if (A == 0) goto L025A;
      }
    }
    j = 1;
L025A:
    if (j != 0) {
      load_defaults();
      i = 0;
      while (1) {
        R2R1 = c[0xCB45 + LO(i * 3)]_w;
        A = ~(c[0xCB46 + LO(i * 3)]);
        R3 = c[0xCB44 + LO(i * 3)];
        if (c[0xCB46 + LO(i * 3)] == 0xFF) {
          A = ~(R2);
        }
        if (A == 0) break;
        x1CDA = R3;
        x1CDB = R2;
        x1CDC = R1;
        i++;
        setup_sync(R3R2R1, 1);
      }
      text_pos(0, 0x0A);
      print(" DEFAULT LOADED ");
      R5 = 0x0A;
    }
    rtc_control = 0xC0;
    rtc_day = rtc_day & 7;
    rtc_control = 0;
    key_step = 1;
    20.1 = 0;
    24.1 = 1;
    backlight_s = 0x3C;
    contrast_set(p_contrast, R5);
    dac_write(0x2113, gain);
    xFE0D = 2;
    xFE15 = 0xFE;
    xFE11 = 2;
    xFE19 = 0xFE;
    remote = 0;
    20.5 = 0;
    slave_reset();
    slave_link_init();
    t2 = slave_hello();
    j = t2;
    TR0 = 0;
    slave_cmd(0x54);
    t3 = slave_read(2);
    j = t3 + j;
    TR0 = 1;
    slave_cmd(0x53);
    t4 = slave_read(1);
    j = t4 + j;
    i = 0;
    while (1) {
      R2R1 = c[0xCB45 + LO(i * 3)]_w;
      A = ~(c[0xCB46 + LO(i * 3)]);
      R3 = c[0xCB44 + LO(i * 3)];
      if (c[0xCB46 + LO(i * 3)] == 0xFF) {
        A = ~(R2);
      }
      if (A == 0) break;
      x1CDA = R3;
      x1CDB = R2;
      x1CDC = R1;
      i++;
      setup_sync(R3R2R1, 0);
    }
    beep(0x57);
    timer55 = 0x31;
    wait_timer55(A);
    if (j != 0) {
      lcd_clear_text();
      gfx_clear();
      gfx_show();
      text_pos(4, 7);
      beep(0x54);
      print("ERROR #1");
      text_pos(2, 0x0B);
      print("SWITCH OFF !");
      while (1) {
      }
    }
    if (next_state == 0x54) {
      if (x1F3E == 2) goto L03B6;
    }
    menu_no = 0;
L03B6:
    seconds_w = x2186_w;
    batt_on = 1;
    IE1 = 0;
    EX1 = 1;
    goto_state(cC60B_p);
    return;
L1B5A:
    A = 0;
    R0 = 0x7F;
    while (1) {
      d[R0] = A;
      t5 = R0 - 1 != 0;
      R0 = R0 - 1;
      if (t5) continue;
    }
    SP = 0x7E;
  }
}

/* 0000B */
void sub_000B(R6R7, DPHDPL, R5, A, B)
{
  isr_tick(R6R7, DPHDPL, DPH1DPL1, R5, A);
}

/* 00013 */
void sub_0013()
{
  isr_key();
}

/* 0001B */
void sub_001B()
{
  return /*RETI*/;
}

/* 00023 */
void sub_0023(DPHDPL, A)
{
  isr_serial0(DPHDPL, A);
}

/* 0002B */
void sub_002B()
{
  return /*RETI*/;
}

/* 00033 */
void sub_0033()
{
  return /*RETI*/;
}

/* 0003B */
void sub_003B()
{
  return /*RETI*/;
}

/* 00043 */
void sub_0043()
{
  return /*RETI*/;
}

/* 0004B */
void sub_004B()
{
  return /*RETI*/;
}

/* 00053 */
void sub_0053()
{
  return /*RETI*/;
}

/* 0005B */
void sub_005B()
{
  return /*RETI*/;
}

/* 00063 */
void sub_0063(A, C)
{
  isr_watchdog_beep(A);
}

/* 00080  R7: 0 peak search, 1 Cs peak for the stabilisation (bank 1)  called from 2D7A 35FD 7624 */
void far_call(R7, R0)
{
  x0000 = POP();
  x0001 = POP();
  EA = 0;
  P1.4 = 0;
  P1.5 = 0;
  t1 = latch0_copy | 2;
  latch0_copy = latch0_copy | 2;
  x[R0] = t1;
  P1.4 = 1;
  P1.5 = 1;
  goto *(LO(R7 * 3) + 0xFE00);
}

/* 000B1 */
void far_return(R0)
{
  P1.4 = 0;
  P1.5 = 0;
  t1 = latch0_copy & 0xFD;
  latch0_copy = latch0_copy & 0xFD;
  x[R0] = t1;
  P1.4 = 1;
  P1.5 = 1;
  EA = 1;
}

/* 003D9  state T: show a menu and handle the buttons */
void menu_run(R6)
{
  gfx_clear();
  lcd_clear_text();
  gfx_show();
  while (1) {
    x1CDA_p = c[0xC617 + LO(menu_no * 3)]_p;
    gfx_clear();
    lcd_clear_text();
    gfx_pos(0, 0);
    gfx_bitmap_ref(x1CDA_p, DPH1DPL1);
    gfx_pos(0x0C, 0);
    t1 = gfx_bitmap(DPH1DPL1, c:cC1D8);
    t2 = battery_draw({R6,0x0C}, BYTE2(t1));
    R6 = HI(t2);
    R7 = p_nicd;
    if (p_nicd != 0) {
      if ((battery < 0x28)) goto L044D;
    }
    if (R7 == 0) {
      if ((battery < 0x20)) {
L044D:
        power_bit(0);
        text_pos(0, 7);
        print("  LOW BATTERY!  ");
        gfx_show();
        beep(0x54);
        R5 = 7;
        while (1) {
          t3 = idle(R6, R5);
          R5 = BYTE2(t3);
          R6 = BYTE1(t3);
          if (key_count == 0) continue;
          t4 = key_get();
          key = t4;
        }
      }
    }
    i = 0;
    while (1) {
      if (i >= *[x1CDA_p + 3]) break;
      d5A_w = i;
      x1CD7 = x1CDA;
      x1CD8_w = x1CDB_w + d5A_w * 0x001D;
      d65 = *[{x1CDA,x1CDB_w + d5A_w * 0x001D + 5}];
      d67 = *[{x1CDA,x1CDB_w + d5A_w * 0x001D + 6}];
      text_pos(d65, *[{x1CDA,x1CDB_w + d5A_w * 0x001D + 6}]);
      print(x1CD7_p + 8);
      i++;
    }
    R6 = *[x1CDA_p];
    if ((*[x1CDA_p + 3] - 1 < x[0x1F46 + *[x1CDA_p]])) {
      x[0x1F46 + *[x1CDA_p]] = 0;
    }
    i = x[0x1F46 + R6];
    d5A_w = x[0x1F46 + R6];
    x1CD7 = x1CDA;
    x1CD8_w = x1CDB_w + d5A_w * 0x001D;
    d65 = *[{x1CDA,x1CDB_w + d5A_w * 0x001D + 5}];
    d67 = *[{x1CDA,x1CDB_w + d5A_w * 0x001D + 6}];
    t5 = HI(d5A_w * 0x001D);
    gfx_pos(d65 - 1, d67);
    gfx_row(6, DPH1DPL1, 3);
    j = 1;
    R6 = t5;
    while (1) {
      if ((*[x1CD7_p + 7] < j)) break;
      gfx_row(7, DPH1DPL1, 0xFF);
      j++;
    }
    gfx_pos(0x0C, 0);
    gfx_show();
    R5 = 0;
    while (1) {
      key = 0;
      t6 = idle(R6, R5);
      if (key_count == 0) {
        R5 = BYTE2(t6);
        R6 = BYTE1(t6);
      } else {
        d65 = 0;
        d67 = *[x1CD7_p + 6];
        t7 = *[x1CD7_p + 6];
        gfx_pos(d65, *[x1CD7_p + 6]);
        t8 = key_get();
        key = t8;
        R5 = t7;
        R6 = BYTE1(t6);
        switch (t8) {
          case 0x12: case 0x13: goto L05E5;
          case '0': goto L05FE;
          case '1': goto L0626;
          case '2': goto L064E;
          case '3': goto L0672;
          case 'D': goto L07CA;
          case 'L': goto L08AE;
          case 'P': goto L0790;
          case 'V': goto L0993;
          case 0xB2: goto L0692;
          default: goto L09CA;
        }
L05E5:
        j = 1;
        DPHDPL = 6;
        while (1) {
          if ((0x10 < j)) break;
          t9 = gfx_row(DPHDPL, DPH1DPL1, 0);
          j++;
          R5 = BYTE2(t9);
        }
        gfx_show();
        goto L09CA;
L05FE:
        if ((0x19 < p_contrast)) {
          if (backlight_s != 0) {
            p_contrast--;
          }
          t10 = contrast_set(p_contrast, R5);
          R5 = BYTE2(t10);
        } else {
          beep(0x54);
          goto L09CA;
L0626:
          if ((p_contrast < 0x27)) {
            if (backlight_s != 0) {
              p_contrast++;
            }
            t11 = contrast_set(p_contrast, R5);
            R5 = BYTE2(t11);
          } else {
            beep(0x54);
            goto L09CA;
L064E:
            if ((i < *[x1CDA_p + 3] - 1)) {
              i++;
            } else {
              i = 0;
              goto L09CA;
L0672:
              if (i != 0) {
                i--;
              } else {
                i = *[x1CDA_p + 3] - 1;
                goto L09CA;
L0692:
                R2R1 = x1CD8_w;
                R3 = x1CD7;
                if (*[x1CD7_p + 0x001D] != 0xFF) {
                  x[0x1F46 + *[{R3,R2R1 + 0x001E}]] = *[x1CD7_p + 0x001D];
                }
                if (*[{R3,R2R1 + 0x001F}] != 0xFF) {
                  x[0x1F46 + *[{R3,R2R1 + 0x0020}]] = *[{R3,R2R1 + 0x001F}];
                }
                if (*[{R3,R2R1 + 0x0019}] == 0x54) {
                  menu_no = *[{R3,R2R1 + 0x001B}];
                  if (*[{R3,R2R1 + 0x001A}] != 0xFF) {
                    x[0x1F46 + menu_no] = *[{R3,R2R1 + 0x001A}];
                  }
                  key = 0x51;
                  sprintf(&msg_buf, "*T%c%c", menu_no, x[0x1F46 + menu_no]);
                  t12 = remote_send4(&msg_buf);
                  R5 = BYTE2(t12);
                  R6 = BYTE1(t12);
                } else {
                  if (*[x1CD7_p + 0x0019] == 0x53) {
                    menu_no = *[x1CD7_p + 0x001B];
                    t13 = goto_state(cC60E_p);
                    R5 = BYTE2(t13);
                    R6 = BYTE1(t13);
                  }
                  if (*[x1CD7_p + 0x0019] == 0x45) {
                    t14 = goto_state(x1CD7_p + 0x0019);
                    R5 = BYTE2(t14);
                    R6 = BYTE1(t14);
                    goto L09CA;
L0790:
                    sprintf(&msg_buf, "*H%c%c", 0, key);
                    remote_send4(&msg_buf);
                    t15 = com_send(0x004A, &p_contrast);
                    com_wait_tx();
                    R5 = 0x4A;
                    R6 = HI(t15);
                    goto L09CA;
L07CA:
                    20.5 = 0;
                    sprintf(&msg_buf, "*H%c%c", 0, key);
                    remote_send4(&msg_buf);
                    d61 = 0x0A;
                    while (1) {
                      timer55 = 2;
                      wait_timer55(A);
                      d61--;
                      checksum = 0;
                      if (rx_count >= 0x4A) break;
                      A = d61;
                      if (d61 != 0) continue;
                    }
                    if (d61 != 0) {
                      j = 0;
                      while (1) {
                        if (j >= 0x4A) break;
                        t16 = com_get();
                        x[&p_contrast + j] = t16;
                        checksum = checksum ^ x[&p_contrast + j];
                        j++;
                      }
                      sprintf(&msg_buf, "*K%c%c", 0, checksum);
                      t17 = remote_send4(&msg_buf);
                      R5 = BYTE2(t17);
                      R6 = BYTE1(t17);
                    } else {
                      while (1) {
                        if (rx_count == 0) break;
                        com_get();
                      }
                      sprintf(&msg_buf, "*!%c%c", 0, key);
                      t18 = remote_send4(&msg_buf);
                      R5 = BYTE2(t18);
                      R6 = BYTE1(t18);
                    }
                    20.5 = 1;
                    goto L09CA;
L08AE:
                    checksum = 0;
                    20.5 = 0;
                    sprintf(&msg_buf, "*H%c%c", 0, key);
                    remote_send4(&msg_buf);
                    d61 = 5;
                    d5A_w = 0;
                    while (1) {
                      if (rx_count != 0) {
                        t19 = com_get();
                        x[&library + d5A_w] = t19;
                        checksum = checksum ^ x[&library + d5A_w];
                        d5B++;
                        if (d5B == 0) {
                          d5A++;
                        }
                        d61 = 5;
                      } else {
                        timer55 = 2;
                        wait_timer55(rx_count);
                        d61--;
                      }
                      if (d61 != 0) continue;
                    }
                    d5C_w = d5A_w;
                    while (1) {
                      if (d5C_w >= d5A_w + 0x001E /*signed*/) break;
                      x[&library + d5C_w] = 0xFF;
                      d5D++;
                      if (d5D == 0) {
                        d5C++;
                      }
                    }
                    20.5 = 1;
                    sprintf(&msg_buf, "*K%c%c", 0, checksum);
                    t20 = remote_send4(&msg_buf);
                    R5 = BYTE2(t20);
                    R6 = BYTE1(t20);
                    goto L09CA;
L0993:
                    sprintf(&msg_buf, "*H%c%c", 0, key);
                    remote_send4(&msg_buf);
                    t21 = com_send(4, c:cFF50);
                    com_wait_tx();
                    R5 = 4;
                    R6 = HI(t21);
                  }
                }
              }
            }
          }
        }
L09CA:
        if (key != 0x51) {
          if ((0x13 < key)) {
            d5A_w = i;
            x1CD7 = x1CDA;
            x1CD8_w = x1CDB_w + d5A_w * 0x001D;
            d65 = *[{x1CDA,x1CDB_w + d5A_w * 0x001D + 5}];
            d67 = *[{x1CDA,x1CDB_w + d5A_w * 0x001D + 6}];
            gfx_pos(d65 - 1, d67);
            gfx_row(6, DPH1DPL1, 3);
            j = 1;
            while (1) {
              if ((*[x1CD7_p + 7] < j)) break;
              gfx_row(7, DPH1DPL1, 0xFF);
              j++;
            }
            gfx_show();
            sprintf(&msg_buf, "*T%c%c", menu_no, i);
            t22 = remote_send4(&msg_buf);
            R5 = BYTE2(t22);
            R6 = BYTE1(t22);
          }
        }
      }
      if (key == 0x51) break;
    }
  }
}

/* 00A86  state S: show a settings screen */
void setup_run(R6)
{
  21.4 = 1;
  gfx_clear();
  lcd_clear_text();
  gfx_show();
  if (26.2) {
    p_range = x1F3B;
  }
  x1CDA_p = c[0xCB44 + LO(menu_no * 3)]_p;
  gfx_pos(0, 0);
  gfx_bitmap_ref(x1CDA_p, DPH1DPL1);
  gfx_pos(0x0C, 0);
  t1 = gfx_bitmap(DPH1DPL1, c:cC1D8);
  battery_draw({R6,0x0C}, BYTE2(t1));
  setup_sync(x1CDA_p, 0);
  x3E0B = *[x1CDA_p + 6];
  x1F3F = *[x1CDA_p + 6];
  i = 0;
  while (1) {
    if (i >= x1F3F) break;
    x[0x1F7B + i] = 1;
    i++;
  }
  i = 0;
  while (1) {
    if (i >= x1F3F) {
      break;
    }
    d5A_w = i;
    x1CD7 = x1CDA;
    x1CD8_w = x1CDB_w + d5A_w * 0x0026;
    t2 = table_value(x[0x211C + i] * 2, HI(x1CDB_w + d5A_w * 0x0026 + 0x002A), x1CDC + d5B * 0x26 + 0x2A);
    j = t2;
    if (j != 0xFF) {
      t3 = table_value(x[0x211C + i] * 2 + 1, HI(x1CD8_w + 0x002A), x1CD9 + 0x2A);
      d28 = t3;
      if (t3 != 0) {
        if (t3 != 2) {
          if (t3 != 0x0A) {
            if (t3 == 1) {
              x[0x1F7B + j] = 1;
            }
          } else {
            x[0x1F7B + j] = 0;
            x[0x211C + j] = 0;
          }
        } else {
          x[0x1F7B + (j & 0x0F)] = 0;
          x[0x1F7B + (swap(j & 0xF0) & 0x0F)] = 1;
        }
      } else {
        x[0x1F7B + j] = 0;
      }
    }
    i++;
  }
  i = 0;
  while (1) {
    if (i >= x1F3F) break;
    if (x[0x1F7B + i] != 0) {
      setup_draw_item(x1CDA_p, i);
    }
    i++;
  }
  i = 0;
  d5A_w = i;
  x1CD7 = x1CDA;
  x1CD8_w = x1CDB_w + d5A_w * 0x0026;
  t4 = HI(d5A_w * 0x0026);
  setup_mark(x1CDA_p + d5A_w * 0x0026);
  gfx_pos(0x0C, 0);
  gfx_show();
  R5 = 0;
  R6 = t4;
  while (1) {
    key = 0;
    t5 = idle(R6, R5);
    R5 = BYTE2(t5);
    R6 = BYTE1(t5);
    if (key_count == 0) continue;
    t6 = key_get();
    key = t6;
    if (t6 != 0x13) {
      if (t6 == 0xB2) {
        goto L0DBF;
      }
      A = t6 - 18;
      C = (t6 - 18 < 0x22);
L0CB3:
      if (!C) {
        goto L0E24;
      }
      switch_jump (A * 3 + 0x0CBF) { goto L0D25; goto L0E24; goto L0E24; goto L0E24; goto L0E24; goto L0E24; goto L0E24; goto L0E24; goto L0E24; goto L0E24; goto L0E24; goto L0E24; goto L0E24; goto L0E24; goto L0E24; goto L0E24; goto L0E24; goto L0E24; goto L0E24; goto L0E24; goto L0E24; goto L0E24; goto L0E24; goto L0E24; goto L0E24; goto L0E24; goto L0E24; goto L0E24; goto L0E24; goto L0E24; goto L0D39; goto L0D73; goto L0DA1; goto L0DB0; }
      goto L0D25;
      R0 = A;
      goto L0E24;
      R0 = A;
      goto L0E24;
      R0 = A;
      goto L0E24;
      R0 = A;
      goto L0E24;
      R0 = A;
      goto L0E24;
      R0 = A;
      goto L0E24;
      R0 = A;
      goto L0E24;
      R0 = A;
      goto L0E24;
      R0 = A;
      goto L0E24;
      R0 = A;
      goto L0E24;
      R0 = A;
      goto L0E24;
      R0 = A;
      goto L0E24;
      R0 = A;
      goto L0E24;
      R0 = A;
      goto L0E24;
      R0 = A;
      goto L0E24;
      R0 = A;
      goto L0E24;
      R0 = A;
      goto L0E24;
      R0 = A;
      goto L0E24;
      R0 = A;
      goto L0E24;
      R0 = A;
      goto L0E24;
      R0 = A;
      goto L0E24;
      R0 = A;
      goto L0E24;
      R0 = A;
      goto L0E24;
      R0 = A;
      goto L0E24;
      R0 = A;
      goto L0E24;
      R0 = A;
      goto L0E24;
      R0 = A;
      goto L0E24;
      R0 = A;
      goto L0E24;
      R0 = A;
      goto L0E24;
      goto L0D39;
      goto L0D73;
      goto L0DA1;
      goto L0DB0;
    }
L0D25:
    t7 = setup_unmark(x1CD7_p);
    gfx_show();
    R5 = BYTE2(t7);
    goto L0E24;
L0D39:
    if ((0 < x[0x211C + i])) {
      x[0x211C + i]--;
      R0 = A;
    } else {
      x[0x211C + i] = *[x1CD7_p + 0x0023] - 1;
      R0 = A;
      goto L0E24;
L0D73:
      if ((x[0x211C + i] < *[x1CD7_p + 0x0023] - 1)) {
        x[0x211C + i] = x[0x211C + i] + 1;
        R0 = A;
      } else {
        x[0x211C + i] = 0;
        R0 = A;
        goto L0E24;
L0DA1:
        t8 = x1F3F - 1;
        t9 = setup_next(i, x1F3F - 1);
        i = LO(t9);
        R0 = A;
        R5 = t8;
        R6 = HI(t9);
        goto L0E24;
L0DB0:
        t10 = x1F3F - 1;
        t11 = setup_prev(i, x1F3F - 1);
        i = LO(t11);
        R0 = A;
        R5 = t10;
        R6 = HI(t11);
        goto L0E24;
L0DBF:
        if (*[x1CDA_p + 3] == 0x54) {
          x21F8 = p_ana_livetime;
          x3DFC_w = p_ana_time_w;
          x1F3B = p_range;
          26.2 = 0;
          menu_no = *[x1CDA_p + 5];
          x[0x1F46 + *[x1CDA_p + 5]] = *[x1CDA_p + 4];
          t12 = goto_state(cC60B_p);
          R5 = BYTE2(t12);
          R6 = BYTE1(t12);
        }
      }
    }
L0E24:
    if ((0x2F < key)) {
      if ((key < 0x34)) {
        sprintf(&msg_buf, "*S%c%c", menu_no, i);
        t13 = remote_send4(&msg_buf);
        R5 = BYTE2(t13);
        R6 = BYTE1(t13);
      }
    }
    if (key != 0x30) {
      if (key != 0x31) {
      }
    } else {
      d5A_w = i;
      x1CD7 = x1CDA;
      x1CD8_w = x1CDB_w + d5A_w * 0x0026;
      d65 = *[{x1CDA,x1CDB_w + d5A_w * 0x0026 + 0x001D}];
      d67 = *[{x1CDA,x1CDB_w + d5A_w * 0x0026 + 0x001E}];
      text_pos(d65, *[{x1CDA,x1CDB_w + d5A_w * 0x0026 + 0x001E}]);
      d62 = *[x1CD7_p + 0x001F] + 1;
      t14 = table_ptr(LO(d62 * x[0x211C + i]), HI(x1CD8_w + 0x0024), x1CD9 + 0x24);
      print(t14);
      setup_store(x1CDA_p, i);
      x21A8 = i;
      while (1) {
        21.4 = 0;
        d5A_w = i;
        x1CD7 = x1CDA;
        x1CD8_w = x1CDB_w + d5A_w * 0x0026;
        t15 = table_value(x[0x211C + i] * 2, HI(x1CDB_w + d5A_w * 0x0026 + 0x002A), x1CDC + d5B * 0x26 + 0x2A);
        j = t15;
        if (j != 0xFF) {
          21.4 = 1;
          t16 = table_value(x[0x211C + i] * 2 + 1, HI(x1CD8_w + 0x002A), x1CD9 + 0x2A);
          d28 = t16;
          x[0x1F7B + j] = d28;
          if (d28 != 0) {
            if (d28 != 1) {
              if (d28 == 2) goto L0FDA;
              if (d28 == 0x3E) {
                goto L1050;
              }
              if (d28 != 0x0A) {
                goto L113E;
              }
              setup_clear_item(x1CDA_p, j);
              x[0x211C + j] = 0;
              goto L113E;
            }
            setup_draw_item(x1CDA_p, j);
            setup_store(x1CDA_p, j);
            goto L113E;
L0FDA:
            setup_clear_item(x1CDA_p, j & 0x0F);
            x[0x1F7B + (j & 0x0F)] = 0;
            setup_draw_item(x1CDA_p, swap(j & 0xF0) & 0x0F);
            x[0x1F7B + (swap(j & 0xF0) & 0x0F)] = 1;
            j = swap(j & 0xF0) & 0x0F;
            setup_store(x1CDA_p, j);
            goto L113E;
          }
          setup_clear_item(x1CDA_p, j);
          goto L113E;
L1050:
          21.4 = 0;
          if (xFE06 != 0) {
            while (1) {
              d5A_w = 1;
              x14C6 = x1CDA;
              x14C7_w = x1CDB_w + d5A_w * 0x0026;
              t17 = table_value(x211D * 2, HI(x1CDB_w + d5A_w * 0x0026 + 0x0027), x1CDC + d5B * 0x26 + 0x27);
              d5A_w = t17;
              d5C_w = 6;
              x14C6 = x1CDA;
              x14C7_w = x1CDB_w + d5C_w * 0x0026;
              t18 = table_value(x2122 * 2, HI(x1CDB_w + d5C_w * 0x0026 + 0x0027), x1CDC + d5D * 0x26 + 0x27);
              d5C_w = t18;
              d5C_w = t18 * 0x003C;
              if ((d5A_w < d5C_w /*signed*/)) break;
              if ((x2122 < *[x14C6_p + 0x0023] - 1)) {
                x2122++;
                continue;
              }
              x2122 = 0;
            }
            setup_draw_item(x1CDA_p, 6);
            setup_store(x1CDA_p, 6);
          }
L113E:
          i = j;
        }
        if (!21.4) break;
      }
      i = x21A8;
      d5A_w = i;
      x1CD7 = x1CDA;
      x1CD8_w = x1CDB_w + d5A_w * 0x0026;
      R5 = 0x26;
      R6 = HI(d5A_w * 0x0026);
    }
    if (key != 0x32) {
      if (key != 0x33) {
        continue;
      }
    }
    d5A_w = i;
    x1CD7 = x1CDA;
    x1CD8_w = x1CDB_w + d5A_w * 0x0026;
    t19 = HI(d5A_w * 0x0026);
    t20 = setup_mark(x1CDA_p + d5A_w * 0x0026);
    gfx_show();
    R5 = BYTE2(t20);
    R6 = t19;
  }
}

/* 011BC  find the table index of every setting, or set index 0  called from 0297 035E 0AF6 1A5F */
void setup_sync(R3R2R1, R5)
{
  x3F24 = R3;
  x3F25 = R2;
  x3F26 = R1;
  x3F27 = R5;
  x3F2B = 0;
  while (1) {
    if (x3F2B >= *[x3F24_p + 6]) {
      break;
    }
    d5A_w = x3F2B;
    x[0x211C + x3F2B] = 0;
    x3F28 = x3F24;
    x3F29_w = x3F25_w + d5A_w * 0x0026;
    x3F2C = 0;
    while (1) {
      if (x3F2C >= *[x3F28_p + 0x0023]) {
        break;
      }
      if (*[x3F28_p + 0x0027] != 3) {
        if (*[x3F28_p + 0x0027] == 1) {
          t1 = table_ptr(0, HI(x3F29_w + 0x0020), x3F2A + 0x20);
          x2130 = BYTE2(t1);
          x2131 = BYTE1(t1);
          x2132 = LO(t1);
          t2 = table_value(x3F2C, HI(x3F29_w + 0x0027), x3F2A + 0x27);
          A = *[x2130_p] ^ LO(t2);
          if (*[x2130_p] == LO(t2)) {
            A = HI(t2);
          }
          if (A == 0) {
            x[0x211C + x3F2B] = x3F2C;
            x3F2C = 0xFE;
          }
        }
      } else {
        t3 = table_ptr(0, HI(x3F29_w + 0x0020), x3F2A + 0x20);
        x218F = BYTE2(t3);
        x2190 = BYTE1(t3);
        x2191 = LO(t3);
        t4 = table_value(x3F2C * 2, HI(x3F29_w + 0x0027), x3F2A + 0x27);
        A = *[x218F_p + 1] ^ LO(t4);
        if (*[x218F_p + 1] == LO(t4)) {
          A = HI(t4) ^ *[x218F_p];
        }
        if (A == 0) {
          x[0x211C + x3F2B] = x3F2C;
          x3F2C = 0xFE;
        }
      }
      x3F2C++;
    }
    if (x3F27 != 0) {
      x[0x211C + x3F2B] = 0;
    }
    setup_store(x3F24_p, x3F2B);
    x3F2B++;
  }
  x1F3B = p_range;
}

/* 01360  called from 0C83 11B2 */
R5 setup_mark(R3R2R1)
{
  x14B3 = R3;
  x14B4 = R2;
  x14B5 = R1;
  d65 = *[{R3,R2R1 + 0x001D}];
  d67 = *[{R3,R2R1 + 0x001E}];
  gfx_pos(d65 - 1, d67);
  t1 = gfx_row(0x001E, DPH1DPL1, 3);
  x14B6 = 1;
  R5 = BYTE2(t1);
  while (1) {
    if ((*[x14B3_p + 0x001F] < x14B6)) break;
    t2 = gfx_row(0x14B6, DPH1DPL1, 0xFF);
    x14B6++;
    R5 = BYTE2(t2);
  }
}

/* 013B7  called from 0D30 */
R5 setup_unmark(R3R2R1)
{
  x14B7 = R3;
  x14B8 = R2;
  x14B9 = R1;
  d65 = *[{R3,R2R1 + 0x001D}] - 1;
  d67 = *[{R3,R2R1 + 0x001E}];
  t1 = *[{R3,R2R1 + 0x001E}];
  gfx_pos(d65, *[{R3,R2R1 + 0x001E}]);
  x14BA = 0;
  R5 = t1;
  while (1) {
    if ((*[x14B7_p + 0x001F] < x14BA)) break;
    t2 = gfx_row(0x14BA, DPH1DPL1, 0);
    x14BA++;
    R5 = BYTE2(t2);
  }
}

/* 01406  called from 0DA9 */
R6R7 setup_next(R7, R5)
{
  while (1) {
    t1 = R5 >= R7 + 1;
    R7 = R7 + 1;
    if (!t1) {
      R7 = 0;
    }
    if (x[0x1F7B + R7] == 0) continue;
    if (x[0x1F7B + R7] == 0x0A) continue;
  }
  return {R4,R5,x[0x1F7B + R7],R7};
}

/* 01421  called from 0DB8 */
R6R7 setup_prev(R7, R5)
{
  while (1) {
    t1 = R7 - 1 != 0xFF;
    R7 = R7 - 1;
    if (!t1) {
      R7 = R5;
    }
    if (x[0x1F7B + R7] == 0) continue;
    if (x[0x1F7B + R7] == 0x0A) continue;
  }
  return {R4,R5,x[0x1F7B + R7],R7};
}

/* 0143B  called from 0C50 0FC4 1010 112B */
void setup_draw_item(R3R2R1, R5)
{
  x14BB = R5;
  d5A_w = x14BB;
  x14BC = R3;
  x14BD_w = R2R1 + d5A_w * 0x0026;
  d65 = *[{R3,R2R1 + d5A_w * 0x0026 + 9}];
  d67 = *[{R3,R2R1 + d5A_w * 0x0026 + 0x000A}];
  text_pos(d65, *[{R3,R2R1 + d5A_w * 0x0026 + 0x000A}]);
  print(x14BC_p + 0x000C);
  d65 = *[x14BC_p + 0x001D];
  d67 = *[x14BC_p + 0x001E];
  text_pos(d65, *[x14BC_p + 0x001E]);
  t1 = table_ptr(LO(x[0x211C + x14BB] * (*[x14BC_p + 0x001F] + 1)), HI(x14BD_w + 0x0024), x14BE + 0x24);
  print(t1);
}

/* 014DD  called from 0FA4 0FEA 104A */
void setup_clear_item(R3R2R1, R5)
{
  d65 = 0;
  d67 = *[{R3,R2R1 + R5 * 0x0026 + 0x000A}];
  text_pos(d65, *[{R3,R2R1 + R5 * 0x0026 + 0x000A}]);
  print("                ");
}

/* 01509  write the chosen value to its parameter  called from 0EEF 0FD4 1037 113B 134B */
void setup_store(R3R2R1, R5)
{
  x3F2D = R5;
  x3F2E = R3;
  x3F2F_w = R2R1 + x3F2D * 0x0026;
  if (*[{R3,R2R1 + x3F2D * 0x0026 + 0x0027}] != 3) {
    if (*[{R3,R2R1 + x3F2D * 0x0026 + 0x0027}] != 1) {
      goto L15E0;
    }
    t1 = table_ptr(0, HI(x3F2F_w + 0x0020), x3F30 + 0x20);
    x2130 = BYTE2(t1);
    x2131 = BYTE1(t1);
    x2132 = LO(t1);
    t2 = table_value(x[0x211C + x3F2D], HI(x3F2F_w + 0x0027), x3F30 + 0x27);
    *(x2130_p) = t2;
    return;
  }
  t3 = table_ptr(0, HI(x3F2F_w + 0x0020), x3F30 + 0x20);
  x218F = BYTE2(t3);
  x2190 = BYTE1(t3);
  x2191 = LO(t3);
  t4 = table_value(x[0x211C + x3F2D] * 2, HI(x3F2F_w + 0x0027), x3F30 + 0x27);
  *(x218F_p)_w = t4;
L15E0:
}

/* 015E1  called from 9B90 9E02 */
R5R6 power_off_countdown()
{
  lcd_clear_text();
  gfx_clear();
  gfx_pos(1, 5);
  gfx_bitmap(DPH1DPL1, c:cC27D);
  gfx_show();
  com_off();
  remote = 0;
  d5E_w = 3;
  while (1) {
    gfx_pos(7, 8);
    t1 = HI(d5E_w * 0x0022);
    t2 = gfx_bitmap(DPH1DPL1, c:(0xB07C + d5E_w * 0x0022));
    gfx_show();
    R5 = BYTE2(t2);
    R6 = t1;
    if (d5E_w != 0) {
      t3 = d5F;
      d5F--;
      if (t3 == 0) {
        d5E--;
      }
    }
    d5C_w = 0;
L163A:
    if (d5C_w >= 3 /*signed*/) continue;
  }
  if (d5C_w == 1) {
    TR2 = 0;
  }
  d5A_w = 0;
  while (1) {
    if (d5A_w >= 0x9C40) break;
    if (P3.3) {
      EIE = 0;
      T2MOD = 0;
      key_flush();
      return R4R5R6R7;
    }
    d5B++;
    if (d5B == 0) {
      d5A++;
    }
  }
  d5D++;
  if (d5D == 0) {
    d5C++;
  }
  goto L163A;
}

/* 01682  send 4 bytes if in remote mode  called from 0736 07B4 07F0 0872 08A6 08D9 098E 09B7 and 31 more */
R5R6 remote_send4(R3R2R1)
{
  if (remote) {
    t1 = com_send(4, R3R2R1);
    com_wait_tx();
    R5 = 4;
    R6 = HI(t1);
  }
  return R4R5R6R7;
}

/* 01690  called from 025E 1A16 */
R5 load_defaults()
{
  nvram_clear();
  i = 0;
  while (1) {
    if (i >= 0x0B) break;
    x[0x2100 + i] = c[0xB071 + i];
    i++;
  }
  p_roi_from_l = 0x64B2CC02;
  p_roi_to_l = 0x78C8E2FE;
  xFE0E_l = 0x32596602;
  xFE16_l = 0x3C6471FE;
  p_ana_time_w = 0x003C;
  x1F46_w = 0x0500;
  x1F49 = 0;
  x1F4E_w = 2;
  cursor_ch = 1;
  x21F3 = 1;
  gain = 0x80;
  gain_f_l = 67;
  x2133 = 0x80;
  x1D00_l = 67;
  rec_count_w = 0;
  rec_end_p = 0x000000;
  x1F68_p = 0x000000;
  x[&rec_table + 3 * 0]_p = 0x000000;
  this_fwhm_l = 0;
  stab_fwhm_l = 0;
  x3E14_l = 0;
  x3E18_l = 0;
  x3E1C_l = 0;
  x3E20_l = 0;
  x3E24_l = 0;
  x1F8E_w = 0;
  x1F75_w = 0;
  this_ch_l = 0;
  stab_peak_l = this_ch_l;
  stab_fwhm_l = this_fwhm_l;
  p_contrast = 0x20;
  x1F97_w = 0x0400;
  p_e2_l = cFF78_l;
  p_e1_l = cFF74_l;
  p_e0_l = cFF70_l;
  p_nai_dose_l = cFF7C_l;
  p_gm_c0_l = cFF80_l;
  p_gm_c1_l = cFF84_l;
  p_gm_c2_l = cFF88_l;
  p_gm_c3_l = cFF8C_l;
  res_const_l = 179.9f;
  x13DD_l = 179.9f;
  d5A_w = 0;
  while (1) {
    if (d5A_w >= 0x0011 /*signed*/) break;
    x[&library + d5A_w] = c[0xD43C + d5A_w];
    d5B++;
    if (d5B == 0) {
      d5A++;
    }
  }
  while (1) {
    if (c[0xD43C + d5A_w] == 0xFF) break;
    i = 0;
    while (1) {
      if (i >= 0x14) break;
      x[&library + d5A_w + i] = c[0xD43C + d5A_w + i];
      i++;
    }
    t1 = carry(0x14, d5B);
    d5B += 0x14;
    d5A += CY(t1);
  }
  x[&library + d5A_w] = 0xFF;
  x3E7D_l = 0x051AFE02;
  x3E81_l = 0x1F95021F;
  x3E85 = 0x8C;
  t2 = sub_EBA2(c:cFF50);
  x212C_l = 0;
}

/* 01959 */
void state_default()
{
  lcd_clear_text();
  text_pos(0, 4);
  print(" DEFAULT LOADED ");
  text_pos(0, 6);
  print(c:cADEC);
  sprintf(&msg_buf, "*X%c%c", 0x32, 0x33);
  remote_send4(&msg_buf);
  key_flush();
  i = 0;
  while (1) {
    key = 0;
    if (key_count != 0) {
      t1 = key_get();
      key = t1;
      sprintf(&msg_buf, "*C%c%c", 0, key);
      remote_send4(&msg_buf);
      if (key == 0x33) {
        goto_state(&next_state);
      }
    }
    if (key != 0x32) continue;
    if ((i < 2)) {
      text_pos(LO(i * 6) + 2, 0x0E);
      print(" LOAD");
    }
    i++;
    if (i != 3) continue;
  }
  t2 = load_defaults();
  contrast_set(p_contrast, BYTE2(t2));
  dac_write(0x2113, gain);
  i = 0;
  while (1) {
    R2R1 = c[0xCB45 + LO(i * 3)]_w;
    A = ~(c[0xCB46 + LO(i * 3)]);
    R3 = c[0xCB44 + LO(i * 3)];
    if (c[0xCB46 + LO(i * 3)] == 0xFF) {
      A = ~(R2);
    }
    if (A == 0) break;
    x1CDA = R3;
    x1CDB = R2;
    x1CDC = R1;
    i++;
    setup_sync(R3R2R1, 1);
  }
  x2186_w = p_ana_time_w;
  x3DFC_w = p_ana_time_w;
  t3 = p_ana_time;
  lcd_clear_text();
  text_pos(0, 6);
  print(c:cAE6E);
  text_pos(0, 0x0E);
  print("LONG PRESS DOWN   TO CONTINUE   ");
  key_flush();
  wait_key({t3,0xB2}, 0x0E);
  next_state_p = 0x540500;
  goto_state(&next_state);
}

/* 01ABE  wait for a button; sleeps (PCON stop) after the backlight time  called from 046A 0591 0C93 1D7E 28B4 3DB4 7246 7DB8 and 3 more */
R5R6 idle(R6, R5, R0)
{
  t1 = latch1_bit4(1);
  R7 = t1;
  while (1) {
    if (key_count != 0) break;
    if (backlight_s != 0) continue;
  }
  if (key_count == 0) {
    if (!21.0) {
      EA = 0;
      if (batt_on) {
        battery_measure();
        t2 = battery_draw(R6R7, R5);
        R5 = BYTE2(t2);
        R6 = BYTE1(t2);
      }
      TR0 = 0;
      TF0 = 0;
      IE1 = 0;
      if (!remote) {
        latch1_bit4(0);
        EA = 1;
        PCON = PCON | 2;
        return R4R5R6R7;
      }
      EA = 1;
      PCON = PCON | 1;
      if (remote) {
        20.5 = 1;
      }
    }
  }
  return R4R5R6R7;
}

/* 01B66 */
void state_analysis()
{
  26.2 = 0;
  t1 = clock_seconds();
  time_now_l = t1;
  R6 = BYTE1(t1);
  if (xFE06 != 0) {
    while (1) {
      key = 0;
      clock_on = 1;
      batt_on = 1;
      analysis_measure(R6);
      clock_on = 0;
      batt_on = 0;
      time_now_l = stab_time_l;
      if (key == 0xB2) {
        goto L1CF5;
      }
      if (slave_err != 0) {
        goto L1CF5;
      }
      if ((x2413_w < 0xFDE7)) {
        if (xFE06 == 1) {
          sub_38A7();
        }
      } else {
        text_pos(2, 7);
        print("MEMORY FULL!");
        beep(0x54);
      }
      if (xFE06 == 2) {
        sub_374E();
      }
      lcd_clear_text();
      gfx_clear();
      gfx_show();
      end_time();
      24.3 = 0;
      text_pos(0, 5);
      print("  WAIT FOR NEXT ");
      text_pos(0, 7);
      print("    START AT    ");
      while (1) {
        TR0 = 0;
        while (1) {
          rtc_control = 0xC0;
          x2207 = rtc_sec;
          rtc_control = 0;
          R7 = rtc_sec;
          if (rtc_sec != x38CE) break;
          if (key_count == 0) continue;
        }
        TH0 = 0x3C;
        TL0 = 0xB5;
        d4A = 5;
        TR0 = 1;
        rtc_control = 0xC0;
        sprintf(&msg_buf, "%02bX:%02bX:%02bX", rtc_hour, rtc_min, R7);
        x38CE = rtc_sec;
        rtc_control = 0;
        text_pos(4, 0x0C);
        print(&msg_buf);
        t2 = sprintf(&text_buf, "%02bX:%02bX:%02bX", x14CB, x1CD2, x14BF);
        text_pos(4, 0x0A);
        print(&text_buf);
        t3 = memcmp(2, 2);
        R6 = HI(t2);
        if (t3 == 0) {
          24.3 = 1;
        }
        if (24.3) break;
        if (key_count != 0) break;
      }
      if (key_count != 0) break;
    }
    lcd_clear_text();
    key_flush();
L1CF5:
    goto_state(&next_state);
    return;
  }
  goto_address(c:analysis_measure);
}

/* 01D09  called from 1E12 5FCC */
R7 stab_timeout_check()
{
  key = 0xB2;
  if (time_now_l - stab_time_l != 14400) {
    if (time_now_l - stab_time_l >= 14400) goto L1D33;
  }
  goto L1DC0;
L1D33:
  text_pos(0, 5);
  print("  STAB-TIMEOUT      exceeded                      STABILIZATION  is recommended ");
  text_pos(0, 0x0D);
  print("LONG PRESS DOWN   TO CONTINUE    OR UP TO EXIT  ");
  sprintf(&msg_buf, "*X%c%c", 0x33, 0xB2);
  t1 = remote_send4(&msg_buf);
  R5 = BYTE2(t1);
  R6 = BYTE1(t1);
  while (1) {
    key = 0;
    t2 = idle(R6, R5);
    R5 = BYTE2(t2);
    R6 = BYTE1(t2);
    if (key_count != 0) {
      t3 = key_get();
      key = t3;
      sprintf(&msg_buf, "*C%c%c", 0, key);
      t4 = remote_send4(&msg_buf);
      R5 = BYTE2(t4);
      R6 = BYTE1(t4);
    }
    if (key == 0xB2) break;
    if (key != 0x33) continue;
  }
  lcd_clear_text();
L1DC0:
  return key;
}

/* 01DC3  called from 1B81 */
void analysis_measure(R6)
{
  R7 = xFE07;
  if (xFE07 != 0) {
    if ((cursor_ch < 0x40)) {
      x21F3 = 1;
      R6 = cursor_ch;
    } else {
      x21F3 = (LO({swap(cursor_ch + 0xC0),rrc(swap(cursor_ch + 0xC0), carry(cursor_ch, 0xC0))} >> 1) & 3) + 1;
      R6 = cursor_ch + 0xC0;
    }
  }
  x21F3 = LO(x21F3 * R7);
  peak_count_w = 0;
  24.4 = 0;
  d4C = 0;
  x21B5 = 0;
  screen_title(c:cB3B6, R6);
  sub_29A2(DPHDPL);
  gfx_show();
  t1 = stab_timeout_check();
  if (t1 != 0xB2) {
    next_state_p = 0x540000;
    x1F46 = 1;
    if (xFE06 != 0) {
      SP--;
      SP--;
    }
    goto_state(&next_state);
  }
  dac_write(0x2113, gain);
  p_range = x1F3B;
  range_set(x1F3B);
  slave_reset();
  text_pos(0x0C, 2);
  print("MEAS");
  A = spec_count;
  if (spec_count == 0) {
    A = x3DE6;
  }
  if (A != 0) {
    text_pos(7, 2);
    sprintf(&text_buf, "%4u", spec_count_w);
    print(&text_buf);
  }
  seconds_w = 0;
  text_pos(0, 0x0C);
  print("DT    %");
  text_pos(0, 0x0F);
  time_text();
  print(&text_buf);
  text_pos(8, 0x0C);
  memcpy(0x2402, 5);
  print(&text_buf);
  spectrum_clear();
  spectrum_frame();
  key_flush();
  t2 = slave_hello();
  key = t2;
  if (p_ana_livetime != 0) {
    slave_cmd(0x4C);
  } else {
    slave_cmd(0x43);
  }
  t3 = slave_read(1);
  t4 = t3 + key;
  key = t3 + key;
  if (t4 != 0) {
    text_pos(1, 4);
    print("ERROR #1");
    slave_cmd(0x53);
    text_pos(0x0C, 2);
    print("STOP");
    sprintf(&msg_buf, "*!%c%c", 0, 1);
    t5 = remote_send4(&msg_buf);
    beep(0x54);
    wait_key({BYTE1(t5),0xB2}, BYTE2(t5));
    clock_on = 0;
    if (xFE06 != 0) {
      goto L2323;
    }
    x1F48 = x1F4F;
    goto_state(&next_state);
  }
  clock_read();
  24.1 = 1;
  clock_on = 1;
  second_flag = 0;
  23.0 = 1;
  slave_first_done = 0;
  23.4 = 0;
  ana_running = 1;
  while (1) {
    if (!23.4) continue;
    while (1) {
      if (!ana_running) {
        break;
      }
      if (slave_err != 0) {
        ana_running = 0;
        slave_cmd(0x53);
        key_flush();
        IE1 = 0;
        EX1 = 1;
        TMOD = TMOD & 0xF7;
        text_pos(1, 4);
        print("ERROR #1");
        text_pos(0x0C, 2);
        print("STOP");
        sprintf(&msg_buf, "*!%c%c", 0, 1);
        t6 = remote_send4(&msg_buf);
        beep(0x54);
        wait_key({BYTE1(t6),0xB2}, BYTE2(t6));
        clock_on = 0;
        x2186_w = seconds_w;
        if (xFE06 != 0) {
          goto L2323;
        }
        x1F48 = x1F4F;
        t7 = goto_state(&next_state);
        R6 = HI(t7);
        goto L206C;
      }
      if (23.0) {
        23.0 = 0;
        d48_w = 0;
        dead_time_w = 0x03E8;
        x3E06_l = 0;
        x3E02_l = pulses_total_l;
        x1F99_l = 0;
        R6 = x220F;
      } else {
        t8 = analysis_accumulate();
        R6 = HI(t8);
      }
L206C:
      if (24.4) {
        spectrum_frame();
        gfx_show();
        text_pos(0, 6);
        print("   TERMINATED      BECAUSE OF       OVERFLOW    ");
        text_pos(0x0C, 2);
        print("STOP");
        beep(0x57);
        ana_running = 0;
        key_flush();
        IE1 = 0;
        EX1 = 1;
        TMOD = TMOD & 0xF7;
        t9 = d42;
        d42--;
        R5 = 2;
        if (t9 == 0) {
          seconds--;
        }
        if (xFE06 != 0) {
          break;
        }
        wait_key({R6,0xB2}, R5);
        break;
      }
      A = dead_time;
      if (dead_time == 0) {
        A = x220C;
      }
      if (A != 0) {
        d3D_l = dead_time_w;
        if (p_ana_livetime != 0) {
          x21EE_l = (1000f -. float({d3D,d3E,dead_time,x220C})) /. 10f;
        } else {
          x21EE_l = (float(d3D_l) +. -1000f) *. 100f;
          x21EE_l = x21EE_l /. float(d3D_l);
        }
        x21EE_l = x21EE_l +. 0.5f;
        if ((x21EE_l < 0 /*float*/)) {
          x21EE_l = 0;
        }
        sprintf(&text_buf, "%3.0f", x21EE_l);
        text_pos(3, 0x0C);
        print(&text_buf);
        print("%");
      }
      text_pos(2, 0x0F);
      sprintf(&text_buf, "%5u", seconds_w);
      print(&text_buf);
      spectrum_frame();
      spectrum_fold(x21F3);
      sub_28F4();
      sub_2975();
      roi_sums();
      draw_info_lines();
      text_pos(0, 0x0D);
      sprintf(&text_buf, "CA%5bu CC%6u", cursor_ch, x[cursor_ch * 2 + 5]_w);
      print(&text_buf);
      sub_29DB();
      text_pos(0x0D, 0x0C);
      print(c:(LO(y_scale * 4) + 0xD300 + {HI(y_scale * 4),0x68}));
      while (1) {
        if (second_flag) break;
        t10 = analysis_keys();
        if (t10 != 0xB2) continue;
        ana_running = 0;
        slave_cmd(0x53);
        TMOD = TMOD & 0xF7;
        text_pos(0x0C, 2);
        print("STOP");
        key_flush();
        IE1 = 0;
        EX1 = 1;
        x2186_w = seconds_w;
        if (xFE06 != 0) {
          key = 0xB2;
          return;
        }
        clock_on = 0;
        x1F48 = x1F4F;
        goto_state(&next_state);
      }
      second_flag = 0;
    }
    if (d42 == xFE02) {
      if (seconds == p_ana_time) {
        analysis_accumulate();
      }
    }
    x2186_w = seconds_w;
    slave_cmd(0x53);
    if (xFE05 != 0) {
      beep(0x57);
    }
    clock_on = 0;
    if (xFE06 != 0) break;
    x1F48 = x1F4F;
    goto_state(&next_state);
  }
L2323:
}

/* 02324  called from 2069 22EA */
R6 analysis_accumulate()
{
  d5E_w = 2;
  while (1) {
    if (d5E >= 1) {
      break;
    }
    if ((x[0x2211 + d5E_w * 2]_w + x[d5E_w * 2 + 5]_w < x[0x2211 + d5E_w * 2]_w)) {
      if (p_range == 0) {
        R6 = x[0x2211 + d5E_w * 2];
        if (8 >= d5E_w) goto L23D2;
        if (d5E_w >= 0x000E) goto L23D2;
        if (x21B5 != 0) goto L23D2;
        x21B5 = d5F;
        d5E_w = 0x00FF;
      } else {
        R6 = x[0x2211 + d5E_w * 2];
        if ((4 < d5E_w)) {
          if ((d5E_w < 7)) {
            if (x21B5 == 0) {
              x21B5 = d5F;
              d5E_w = 0x00FF;
            }
          }
        } else {
L23D2:
          if (x21B5 == 0) {
            24.4 = 1;
            return;
          }
        }
      }
    }
    d5F++;
    if (d5F == 0) {
      d5E++;
    }
  }
  d5E_w = 2;
  while (1) {
    if (d5E >= 1) break;
    x[d5E_w * 2 + 5]_w = x[d5E_w * 2 + 5]_w + {x[0x2212 + d5E_w * 2],x[0x2211 + d5E_w * 2]};
    if ((d48_w < x[d5E_w * 2 + 5]_w)) {
      d48_w = x[d5E_w * 2 + 5]_w;
      d2B_w = d5E_w;
    }
    d5F++;
    if (d5F == 0) {
      d5E++;
    }
  }
  x3E06_l += dead_time_w;
  x1F99_l = pulses_total_l - x3E02_l;
}

/* 0247D  called from 2282 28B7 */
R5R6R7 analysis_keys()
{
  key = 0;
  if (key_count != 0) {
    t1 = key_get();
    key = t1;
    if (t1 != 0x11) {
      if (t1 == 0x12) goto L24B0;
      if (t1 == 0x13) goto L24B0;
      if (t1 == 0x30) goto L24C6;
      if (t1 == 0x31) goto L24BD;
      if (t1 == 0x32) goto L24D8;
      if (t1 == 0x33) goto L24D0;
      if (t1 != 0x10) goto L24E1;
    }
    sub_293D();
    spectrum_show();
    goto L24E1;
L24B0:
    24.1 = 0;
    sub_293D();
    spectrum_frame();
    spectrum_show();
    goto L24E1;
L24BD:
    cursor_ch += key_step;
    goto L24E1;
L24C6:
    cursor_ch = cursor_ch - key_step;
    goto L24E1;
L24D0:
    if (y_scale != 0) {
      y_scale--;
      goto L24E1;
L24D8:
      if ((y_scale < 0x0A)) {
        y_scale++;
      }
    }
L24E1:
    if (key != 0x31) {
      if (key != 0x30) {
      }
    } else {
      if (xFE07 != 0) {
        if (cursor_ch != 0) {
          while (1) {
            if (cursor_ch == 0xFF) {
              x21F3 = 3;
              break;
            }
            if (cursor_ch == 1) {
              x21F3 = 1;
              break;
            }
            R7 = cursor_ch;
            if ((cursor_ch < c[0xD42E + x21F3])) {
              if (x21F3 == 1) {
                x21F3 = 3;
              } else {
                x21F3--;
              }
            }
            if ((c[0xD432 + x21F3] < R7)) {
              if (x21F3 == 3) {
                x21F3 = 1;
              } else {
                x21F3++;
              }
            }
            if ((R7 < c[0xD42E + x21F3])) continue;
            if ((c[0xD432 + x21F3] < R7)) continue;
          }
        }
      }
      if (x21F3 != x3DC8) {
        spectrum_frame();
        spectrum_fold(x21F3);
        text_pos(0x0D, 0x0C);
        print(c:(LO(y_scale * 4) + 0xD300 + {HI(y_scale * 4),0x68}));
        sub_28F4();
        sub_2975();
        sub_29DB();
      } else {
        sub_28F4();
        sub_2975();
        spectrum_show();
      }
      x3DC8 = x21F3;
      text_pos(0, 0x0D);
      sprintf(&text_buf, "CA%5bu CC%6u", cursor_ch, x[cursor_ch * 2 + 5]_w);
      print(&text_buf);
      draw_info_lines();
      if (!ana_running) {
        text_pos(0, 0x0C);
        t2 = channel_to_energy(float(cursor_ch));
        sprintf(&text_buf, "EN%5.0f", t2);
        print(&text_buf);
      }
    }
    if (key != 0x32) {
      if (key != 0x33) goto L2666;
    }
    sub_28F4();
    sub_2975();
    sub_29DB();
L2666:
    sprintf(&msg_buf, "*C%c%c", 0, key);
    t3 = remote_send4(&msg_buf);
    R5 = BYTE2(t3);
    R6 = BYTE1(t3);
  }
  return {R4,R5,R6,key};
}

/* 02690 */
void state_see_spectrum(R6)
{
  screen_title(c:cB3B6, R6);
  R7 = xFE07;
  if (xFE07 != 0) {
    if ((cursor_ch < 0x40)) {
      x21F3 = 1;
    } else {
      x21F3 = (LO({swap(cursor_ch + 0xC0),rrc(swap(cursor_ch + 0xC0), carry(cursor_ch, 0xC0))} >> 1) & 3) + 1;
    }
  }
  x21F3 = LO(x21F3 * R7);
  sub_29A2(0x21F3);
  gfx_show();
  text_pos(0x0C, 2);
  print("STOP");
  A = spec_count;
  if (spec_count == 0) {
    A = x3DE6;
  }
  if (A != 0) {
    text_pos(7, 2);
    if (26.2) {
      sprintf(&text_buf, "%4u", x218B_w);
    } else {
      sprintf(&text_buf, "%4u", spec_count_w);
    }
    print(&text_buf);
  }
  text_pos(0, 0x0C);
  if (ana_running) {
    print("DT   0%");
  } else {
    t1 = channel_to_energy(float(cursor_ch));
    sprintf(&text_buf, "EN%5.0f", t1);
    print(&text_buf);
  }
  text_pos(8, 0x0C);
  memcpy(0x2402, 5);
  print(&text_buf);
  if (!26.2) {
    seconds_w = x2186_w;
  }
  text_pos(0, 0x0F);
  time_text();
  print(&text_buf);
  roi_sums();
  spectrum_fold(x21F3);
  sub_28F4();
  sub_2975();
  text_pos(0, 0x0D);
  sprintf(&text_buf, "CA%5bu CC%6u", cursor_ch, x[cursor_ch * 2 + 5]_w);
  print(&text_buf);
  sub_29DB();
  t2 = draw_info_lines();
  text_pos(0x0D, 0x0C);
  print(c:(LO(y_scale * 4) + 0xD300 + {HI(y_scale * 4),0x68}));
  clock_on = 1;
  d5E_w = 2;
  R5 = 0x0C;
  R6 = HI(t2);
  while (1) {
    if (d5E >= 1) break;
    A = ~(x[d5E_w * 2 + 6]);
    R6 = x[d5E_w * 2 + 5];
    if (x[d5E_w * 2 + 6] == 0xFF) {
      A = ~(R6);
    }
    if (A == 0) {
      text_pos(6, 2);
      t3 = sprintf(&text_buf, "OV");
      print(&text_buf);
      R5 = BYTE2(t3);
      R6 = BYTE1(t3);
      break;
    }
    d5F++;
    if (d5F == 0) {
      d5E++;
    }
  }
  key_flush();
  IE1 = 0;
  EX1 = 1;
  while (1) {
    idle(R6, R5);
    t4 = analysis_keys();
    key = LO(t4);
    R6 = BYTE1(t4);
    if (key != 0x32) {
      R5 = BYTE2(t4);
      if (key != 0x33) goto L28E2;
    }
    text_pos(0x0D, 0x0C);
    print(c:(LO(y_scale * 4) + 0xD300 + {HI(y_scale * 4),0x68}));
    R5 = 0x0C;
L28E2:
    if (key != 0xB2) continue;
  }
  clock_on = 0;
  goto_state(&next_state);
}

/* 028F4  called from 220B 25AC 25B7 265D 27DB */
void sub_28F4()
{
  x38D1 = cursor_ch / (2 - xFE07);
  if (x21F3 != 0) {
    x38D1 = x38D1 - LO((x21F3 - 1) * 0x0040);
  }
  t1 = counts_to_y(x[0x247F + x38D1 * 2]_w);
  x20CC = t1;
}

/* 0293D  called from 24A8 24B2 */
void sub_293D()
{
  if (x38D1 != 0) {
    if (x38D1 != 0x7F) {
      d67 = x20CC - 3;
      while (1) {
        if (x20CC - 10 >= d67) break;
        if ((d67 < 0x1C /*signed*/)) break;
        pixel_clear(0x38D1, x38D1, d67);
        d67--;
      }
    }
  }
}

/* 02975  called from 220E 25AF 25BA 2660 27DE */
void sub_2975()
{
  d67 = x20CC - 3;
  while (1) {
    if (x20CC - 10 >= d67) break;
    if ((d67 < 0x1C /*signed*/)) break;
    pixel_set(0x38D1, x38D1, d67);
    d67--;
  }
}

/* 029A2  called from 1E0C 26C8 */
void sub_29A2(DPHDPL)
{
  i = 0;
  while (1) {
    if (i >= 0x80) break;
    pixel_set(DPHDPL, i, 0x1B);
    pixel_set(DPHDPL, i, 0x5B);
    i++;
  }
  i = 0x1B;
  while (1) {
    if (i >= 0x5B) break;
    pixel_set(DPHDPL, 0, i);
    pixel_set(DPHDPL, 0x7F, i);
    i++;
  }
}

/* 029DB  called from 2262 25B2 2663 282C */
void sub_29DB()
{
  d28_p = 0x5AFF00;
  while (1) {
    if (i >= 0x7F) {
      break;
    }
    d18 = d28;
    t1 = i * 2 + 0x2480;
    t2 = counts_to_y(x[0x247F + i * 2]_w);
    d28 = t2;
    if ((d18 < d28)) {
      d62 = d18;
      DPHDPL = t1;
      while (1) {
        if ((d28 < d62)) break;
        pixel_set(DPHDPL, j, d62);
        d62++;
      }
      j++;
      pixel_set(DPHDPL, j, d28);
    } else {
      if ((d28 < d18)) {
        j++;
        pixel_set(t1, j, d18);
        d62 = d18;
        while (1) {
          if ((d62 < d28)) goto L2A61;
          pixel_set(DPHDPL, j, d62);
          d62--;
        }
      }
      if (d28 == d18) {
        j++;
        pixel_set(t1, j, d28);
      }
    }
L2A61:
    i++;
  }
  if (!ana_running) {
    if (peak_count == 0) {
      sub_2ADD();
    } else {
      sub_2BB7();
    }
  }
  gfx_pos(5, 2);
  if (x21F3 != 2) {
    if (x21F3 == 3) goto L2AAD;
    if (x21F3 != 1) goto L2ABD;
    x2130_p = c:cC335;
  } else {
    x2130_p = c:cC34F;
    goto L2ACB;
L2AAD:
    x2130_p = c:cC369;
    goto L2ACB;
L2ABD:
    x2130_p = c:cC383;
  }
L2ACB:
  gfx_bitmap(DPH1DPL1, x2131, x2132);
  gfx_show();
}

/* 02ADD  called from 2A6F */
void sub_2ADD()
{
  i = c[0xD42E + x21F3];
  while (1) {
    if (i >= c[0xD432 + x21F3]) {
      break;
    }
    d65 = 0;
    while (1) {
      if (d65 >= 3 /*signed*/) {
        break;
      }
      if ((x[p_range * 4 + 0xFE0A + {rlc(d65, d65 < 3 /*signed*/) - rlc(d65, d65 < 3 /*signed*/) - CY((d65 & 0x80)),d65}] - 1 < i)) {
        if (x[p_range * 4 + 0xFE12 + {rlc(d65, d65 < 3 /*signed*/) - rlc(d65, d65 < 3 /*signed*/) - CY((d65 & 0x80)),d65}] >= i) {
          d28 = i / (2 - xFE07);
          if (x21F3 != 0) {
            d28 = d28 - LO((x21F3 - 1) * 0x0040);
          } else {
            i++;
          }
          t1 = d28 * 2 + 0x2480;
          t2 = counts_to_y(x[0x247F + d28 * 2]_w);
          j = t2;
          d67 = t2;
          DPHDPL = t1;
          while (1) {
            if ((0x5A < d67 /*signed*/)) break;
            pixel_set(DPHDPL, d28, d67);
            d67++;
          }
        }
      }
      d65++;
    }
    i++;
  }
}

/* 02BB7  called from 2A74 */
void sub_2BB7()
{
  i = 0;
  while (1) {
    if (i >= peak_count) {
      break;
    }
    if (x[&peak_from + i] >= c[0xD42E + x21F3]) {
      if (c[0xD432 + x21F3] >= x[&peak_to + i]) {
        d28 = x[&peak_from + i] / (2 - xFE07);
        R1 = x[&peak_to + i];
        R6 = 2 - xFE07;
        if (x21F3 != 0) {
          d28 = d28 - LO((x21F3 - 1) * 0x0040);
        }
        j = R1 / R6;
        if (x21F3 != 0) {
          j = j - LO((x21F3 - 1) * 0x0040);
        }
        x13FD_l = float(x[0x247F + d28 * 2]_w);
        x1401_l = float(x[0x247F + j * 2]_w);
        x1405_l = float(j - d28);
        x1F77_l = x1401_l -. x13FD_l;
        x1F77_l = x1F77_l /. x1405_l;
        x1F71_l = x13FD_l;
        x1F71_l = x1F71_l -. float(d28) *. x1F77_l;
        d65 = d28;
        while (1) {
          if ((j < d65)) break;
          x140D_l = float(d65) *. x1F77_l +. x1F71_l;
          t1 = counts_to_y({BYTE1(int(x140D_l)),LO(int(x140D_l))});
          d67 = t1;
          while (1) {
            t2 = {rlc(d65, C) - rlc(d65, C) - CY((d65 & 0x80)),d65} * 2 + 0x2480;
            t3 = counts_to_y(x[0x247F + {rlc(d65, C) - rlc(d65, C) - CY((d65 & 0x80)),d65} * 2]_w);
            if ((d67 < t3)) break;
            pixel_set(t2, d65, d67);
            d67--;
          }
          d65++;
        }
      }
    }
    i++;
  }
}

/* 02D5A */
void state_nuclide_ident(R6)
{
  nuclide_count = 0;
  screen_title(c:cBC16, R6);
  text_pos(2, 8);
  print("COMPUTING ...");
  far_call(0);
  lcd_clear_text();
  if (peak_count != 0) {
    d5A_w = 0x0011;
    d62 = 0;
    while (1) {
      if (x[&library + d5A_w] == 0xFF) {
        break;
      }
      d5E_w = 0;
      x1F50 = 1;
      d28_w = 0;
      while (1) {
        if (j >= 5) {
          break;
        }
        if (x[0xE002 + {HI(j * 2),LO(j * 2)} + d5A_w]_w == 0) {
          break;
        }
        if ((x[0xE002 + {HI(j * 2),LO(j * 2)} + d5A_w] < 0 /*signed*/)) {
          x20CD = 0xFF;
          x1F50 = 0;
          R4R5 = x[0xE002 + {HI(j * 2),LO(j * 2)} + d5A_w]_w;
          C = (x[0xE002 + {HI(j * 2),LO(j * 2)} + d5A_w] < 0 /*signed*/);
        } else {
          x20CD = 1;
          R4R5 = x[0xE002 + {HI(j * 2),LO(j * 2)} + d5A_w]_w;
          C = (x[0xE002 + {HI(j * 2),LO(j * 2)} + d5A_w] < 0 /*signed*/);
        }
        energy_window({rlc(x20CD, C) - rlc(x20CD, C) - CY((x20CD & 0x80)),x20CD} * R4R5);
        i = 0;
        while (1) {
          if (i >= peak_count) {
            break;
          }
          if (x[&peak_used + i] == 0) {
            x[0x1CCC + d5E_w] = 0;
            if (x[&peak_energy + i * 4]_l >= float(win_low_w) /*float*/) {
              if (x[&peak_energy + i * 4]_l != float(win_high_w)) {
                if (x[&peak_energy + i * 4]_l >= float(win_high_w) /*float*/) goto L2EC8;
              }
              if (x20CD == 0xFF) {
                x1F50 = 1;
              }
              x[0x1CCC + d28] = i;
              d28++;
              if (j >= x[0xE001 + d5A_w]) break;
              d5F++;
              if (d5F == 0) {
                d5E++;
              }
              break;
            }
          }
L2EC8:
          i++;
        }
        j++;
      }
      if (d5E_w >= x[&library + d5A_w]) {
        if (x1F50 != 0) {
          x[0x2134 + nuclide_count * 4]_l = 0;
          i = 0;
          while (1) {
            if (i >= d28) break;
            x[&peak_used + x[0x1CCC + i]] = 1;
            x[0x2134 + nuclide_count * 4]_l = x[0x2134 + nuclide_count * 4]_l +. x[&peak_area + x[0x1CCC + i] * 4]_l;
            i++;
          }
          x[0x3DB4 + nuclide_count] = nuclide_count;
          t1 = nuclide_count;
          nuclide_count++;
          x[0x21C6 + t1 * 2]_w = d5A_w;
        }
      }
      t2 = carry(0x14, d5B);
      d5B += 0x14;
      d5A += CY(t2);
    }
  }
  x[0x2134 + nuclide_count * 4]_l = 0;
  i = 0;
  while (1) {
    if (i >= peak_count) break;
    if (x[&peak_used + i] == 0) {
      x[0x2134 + nuclide_count * 4]_l = x[0x2134 + nuclide_count * 4]_l +. x[&peak_area + i * 4]_l;
    }
    i++;
  }
  R6 = x[0x2136 + nuclide_count * 4];
  if ((x[0x2134 + nuclide_count * 4] | x[0x2135 + nuclide_count * 4] | x[0x2136 + nuclide_count * 4] | x[0x2137 + nuclide_count * 4]) != 0) {
    x[0x3DB4 + nuclide_count] = nuclide_count;
    t3 = nuclide_count;
    nuclide_count++;
    x[0x21C6 + t3 * 2]_w = 0x00FF;
    R6 = HI(t3 * 2);
  }
  while (1) {
    d28 = 0;
    i = 1;
    while (1) {
      if (i >= nuclide_count) {
        break;
      }
      R6 = x[0x2136 + x[0x3DB3 + i] * 4];
      if ((x[0x2134 + x[0x3DB3 + i] * 4]_l < x[0x2134 + x[0x3DB4 + i] * 4]_l /*float*/)) {
        d28_w = x[0x3DB3 + i] + 0x0100;
        x[0x3DB3 + i] = x[0x3DB4 + i];
        x[0x3DB4 + i] = j;
      }
      i++;
    }
    if (d28 == 0) break;
  }
  x21F2 = d28;
  x20FF = d28;
  if ((0 < nuclide_count)) {
    x2188_p = next_state_p;
    goto_address(c:nuclide_list_page);
  }
  text_pos(0, 6);
  print("NO NUCLIDES HAVE   BEEN FOUND");
  text_pos(0, 0x0E);
  print("LONG PRESS DOWN   TO CONTINUE   ");
  wait_key({R6,0xB2}, 0x0E);
  goto_state(&next_state);
}

/* 03165  fill the result menu at F000, six lines a page */
void nuclide_list_page()
{
  i = 0;
  while (1) {
    if (i >= 0xCF) break;
    x[0xF000 + i] = c[0xCA75 + i];
    i++;
  }
  d28 = 8;
  i = 0;
  while (1) {
    if ((~(x[0x21C7 + x[0x3DB4 + x21F2] * 2]) | x[0x21C6 + x[0x3DB4 + x21F2] * 2]) == 0) {
      sprintf(x:(0xF000 + d28), "N.I.   %7.0f", x[0x2134 + x[0x3DB4 + x21F2] * 4]_l);
    } else {
      sprintf(x:(0xF000 + d28), "%s%7.0f", x:(0xE00C + x[0x21C6 + x[0x3DB4 + x21F2] * 2]_w), x[0x2134 + x[0x3DB4 + x21F2] * 4]_l);
    }
    d28 += 0x1D;
    i++;
    x21F2++;
    if (i != 6) {
      if (x21F2 != nuclide_count) {
        continue;
      }
    }
    xF003 = i + 1;
    x[0xEFFF + d28] = 6;
    if (x21F2 == nuclide_count) {
      sprintf(x:({x21F2 ^ nuclide_count,0} + (d28 + 0xF000)), "RETURN");
      x[0xF011 + d28]_p = x2188_p;
    } else {
      sprintf(x:(0xF000 + d28), "-MORE-");
      x21A9_w = 0x3165;
      x2130_p = &x21A9;
      x[0xF011 + d28]_p = ptr69:(x21A9_w);
    }
    x20FF++;
    next_state_p = 0x540105;
    x1F4B = 1;
    goto_state(&next_state);
  }
}

/* 03383 */
void state_library_page()
{
  t1 = LO((x20FF - 1) * 6) + i;
  i = LO((x20FF - 1) * 6) + i;
  x21AC_w = HI(x[0x21C6 + x[0x3DB4 + t1] * 2]_w + 0xE000) + 0x0200;
  x21AE = x[0x21C7 + x[0x3DB4 + t1] * 2];
  screen_title(c:cBC16, x[0x21C6 + x[0x3DB4 + t1] * 2]);
  if ((~(x[0x21C7 + x[0x3DB4 + i] * 2]) | x[0x21C6 + x[0x3DB4 + i] * 2]) != 0) {
    text_pos(0, 3);
    t2 = sprintf(&text_buf, "%s   %bu/%bu", x21AC_p + 0x000C, *[x21AC_p], *[x21AC_p + 1]);
    print(&text_buf);
    d28 = 5;
    i = 0;
    R6 = HI(t2);
    while (1) {
      if (i >= 5) {
        break;
      }
      if ((*[x21AC_p + i * 2 + 2 + 1] | *[x21AC_p + i * 2 + 2]) == 0) {
        break;
      }
      if ((*[x21AC_p + i * 2 + 2] < 0 /*signed*/)) {
        x20CD = 0xFF;
        C = (*[x21AC_p + i * 2 + 2] < 0 /*signed*/);
        R4 = *[x21AC_p + i * 2 + 2];
        R5 = *[x21AC_p + i * 2 + 2 + 1];
      } else {
        x20CD = 1;
        C = (*[x21AC_p + i * 2 + 2] < 0 /*signed*/);
        R4 = *[x21AC_p + i * 2 + 2];
        R5 = *[x21AC_p + i * 2 + 2 + 1];
      }
      energy_window({rlc(x20CD, C) - rlc(x20CD, C) - CY((x20CD & 0x80)),x20CD} * R4R5);
      d62 = 0x3F;
      j = 0;
      while (1) {
        if (j >= peak_count) break;
        if (x[&peak_energy + j * 4]_l >= float(win_low_w) /*float*/) {
          if (x[&peak_energy + j * 4]_l != float(win_high_w)) {
            if (x[&peak_energy + j * 4]_l >= float(win_high_w) /*float*/) goto L3502;
          }
          d62 = 0x2A;
          d65 = j;
          break;
        }
L3502:
        j++;
      }
      text_pos(0, d28);
      t3 = sprintf(&text_buf, "%c%4d ", d62, {rlc(x20CD, C) - rlc(x20CD, C) - CY((x20CD & 0x80)),x20CD} * {*[x21AC_p + i * 2 + 2],*[x21AC_p + i * 2 + 2 + 1]});
      print(&text_buf);
      R6 = HI(t3);
      if (d62 == 0x2A) {
        A = d65;
        R0 = 2;
        R6 = rlc(d65, C) - rlc(d65, C) - CY((d65 & 0x80));
        while (1) {
          t4 = R0 - 1 != 0;
          R0 = R0 - 1;
          R6 = HI(R6A * 2);
          A = A * 2;
          if (t4) continue;
        }
        fwhm_text(x:(A + 0x1200 + {R6,0xA9}));
        print(&text_buf);
        A = d65;
        R0 = 2;
        R6 = rlc(d65, C) - rlc(d65, C) - CY((d65 & 0x80));
        while (1) {
          t5 = R0 - 1 != 0;
          R0 = R0 - 1;
          R6 = HI(R6A * 2);
          A = A * 2;
          if (t5) continue;
        }
        t6 = area_text(x:(A + 0x1200 + {R6,0xF9}));
        print(&text_buf);
        R6 = HI(t6);
      }
      d28++;
      d28++;
      i++;
    }
    text_pos(0, 0x0E);
    print("LONG PRESS DOWN   TO CONTINUE   ");
    R5 = 0x0E;
    goto L35D3;
  }
  t7 = sub_362F({x[0x21C6 + x[0x3DB4 + i] * 2],1});
  R5 = BYTE2(t7);
  R6 = BYTE1(t7);
L35D3:
  wait_key({R6,0xB2}, R5);
  goto_state(&next_state);
}

/* 035E2 */
void state_peak_analysis(R6)
{
  t1 = screen_title(c:cBB90, R6);
  text_pos(2, 8);
  print("COMPUTING ...");
  far_call(0);
  lcd_clear_text();
  if (peak_count != 0) {
    t2 = sub_362F({HI(t1),0});
    R5 = BYTE2(t2);
    R6 = BYTE1(t2);
  } else {
    text_pos(4, 6);
    print("NO PEAKS !");
    R5 = 6;
    R6 = HI(t1);
  }
  wait_key({R6,0xB2}, R5);
  goto_state(&next_state);
}

/* 0362F  called from 35D0 360B */
R5R6 sub_362F(R6R7)
{
  x3E28 = R7;
  text_pos(0, 2);
  print("PPkeV FWHM  AREA");
  x3E29_w = 0;
  R5 = 2;
  while (1) {
    if (x3E28 != 0) {
      if (x[&peak_used + x3E29] != 0) {
      }
    } else {
      if ((5 < x3E2A)) {
        x3E2A = 0;
        text_pos(5, 0x0F);
        print("-more-");
        wait_key({R6,0xB2}, 0x0F);
        lcd_clear_text();
        text_pos(0, 2);
        print("PPkeV FWHM  AREA");
      }
      text_pos(0, x3E2A * 2 + 4);
      sprintf(&text_buf, "%4.0f", x[&peak_energy + x3E29 * 4]_l);
      print(&text_buf);
      text_pos(5, x3E2A * 2 + 4);
      fwhm_text(x:(LO(x3E29 * 4) + 0x1200 + {HI(x3E29 * 4),0xA9}));
      print(&text_buf);
      text_pos(9, x3E2A * 2 + 4);
      t1 = area_text(x:(LO(x3E29 * 4) + 0x1200 + {HI(x3E29 * 4),0xF9}));
      print(&text_buf);
      x3E2A++;
      R5 = BYTE2(t1);
      R6 = BYTE1(t1);
    }
    t2 = x3E29 + 1;
    x3E29++;
    if (t2 >= peak_count) break;
  }
  return {R4,R5,R6,peak_count};
}

/* 0374E  called from 1BDE 389A */
void sub_374E()
{
  com_on();
  store_times();
  header_build(0x0230, 0x41);
  x2130_p = &x21F4;
  t1 = checksum ^ x21F7;
  checksum = checksum ^ x21F7;
  checksum = x21F6 ^ t1;
  checksum = x21F5 ^ (x21F6 ^ t1);
  checksum = x21F4 ^ (x21F5 ^ (x21F6 ^ t1));
  x1D34 = x21F7;
  x1D35 = x21F6;
  x1D36 = x21F5;
  x1D37 = x21F4;
  d5E_w = 0x0033;
  d5A_w = 2;
  while (1) {
    if (d5A >= 1 /*signed*/) break;
    x2130_w = HI(d5A_w * 2 + 5) + 0x0200;
    x2132 = d5B * 2 + 5;
    t2 = checksum ^ x[d5A_w * 2 + 6];
    checksum = checksum ^ x[d5A_w * 2 + 6];
    checksum = x[d5A_w * 2 + 5] ^ t2;
    t3 = x[d5A_w * 2 + 5];
    x[&out_buf + d5E_w] = x[d5A_w * 2 + 6];
    d5F++;
    R5 = t3;
    if (d5F == 0) {
      d5E++;
    }
    x[&out_buf + d5E_w] = R5;
    d5F++;
    if (d5F == 0) {
      d5E++;
    }
    d5B++;
    if (d5B == 0) {
      d5A++;
    }
  }
  x1F34 = checksum;
  com_send(0x0230, &out_buf);
  com_wait_tx();
  com_off();
}

/* 03859 */
void state_output_spectrum(R6)
{
  t1 = screen_title(c:cBE2E, R6);
  text_pos(0, 6);
  print("PRESS BUTTON UP");
  text_pos(0, 8);
  print("   TO START");
  text_pos(0, 0x0A);
  print(" DATA TRANSFER");
  key_flush();
  wait_key({HI(t1),0x33}, 0x0A);
  sub_374E();
  goto_state(&next_state);
}

/* 038A7  called from 1BBD 3AC6 */
void sub_38A7()
{
  rec_end_p = x[{LO(rec_count * 3) + HI(x21B4 * 3 + 0x2583),x21B4 * 3 + 0x83}]_p;
  store_times();
  header_store(0x41);
  x21AC_p = &x21F4;
  x2413_w = x2413_w;
  bank0_write(*[x21AC_p + 3], ?(), ?());
  x2413_w = x2413_w;
  bank0_write(*[x21AC_p + 2], ?(), ?());
  x2413_w = x2413_w;
  bank0_write(*[x21AC_p + 1], ?(), ?());
  x2413_w = x2413_w;
  bank0_write(*[x21AC_p], ?(), ?());
  x21AC_p = &x0005;
  d5E_w = 4;
  while (1) {
    if (d5E >= 2) break;
    x2413_w = x2413_w;
    bank0_write(*[x21AC_p + d5E_w + 1], ?(), ?());
    x2413_w = x2413_w;
    bank0_write(*[x21AC_p + d5E_w], ?(), ?());
    t1 = carry(2, d5F);
    d5F += 2;
    d5E += CY(t1);
  }
  x[{LO(rec_count * 3) + HI(x21B4 * 3 + 0x2586),x21B4 * 3 + 0x86}]_p = rec_end_p;
  t2 = x21B4 + 1;
  x21B4++;
  if (t2 == 0) {
    rec_count++;
  }
  t3 = x3DE6 + 1;
  x3DE6++;
  if (t3 == 0) {
    spec_count++;
  }
}

/* 03A83 */
void state_store_spectrum(R6)
{
  screen_title(c:cBEB4, R6);
  key_flush();
  rec_end_p = x[{LO(rec_count * 3) + HI(x21B4 * 3 + 0x2583),x21B4 * 3 + 0x83}]_p;
  if ((x[{LO(rec_count * 3) + HI(x21B4 * 3 + 0x2583),x21B4 * 3 + 0x83} + 1]_w < 0xFDE7)) {
    sub_38A7();
    text_pos(1, 5);
    sprintf(&text_buf, "SPECTRUM #%4u", spec_count_w);
    print(&text_buf);
    text_pos(0, 7);
    print("STORED IN MEMORY");
    text_pos(0, 0x0A);
    print("AVAILABLE SPACE");
    text_pos(0, 0x0C);
    d5E_w = x[{LO(rec_count * 3) + HI(x21B4 * 3 + 0x2583),x21B4 * 3 + 0x83} + 1]_w;
    t1 = sprintf(&text_buf, "FOR%4u SPECTRA", (0xFFFF - d5E_w) / 0x0215);
    print(&text_buf);
    R6 = HI(t1);
    goto L3BBD;
  }
  t2 = rec_count;
  lcd_clear_text();
  text_pos(2, 6);
  print("MEMORY FULL !");
  text_pos(2, 8);
  print("SPECTRUM NOT");
  text_pos(0, 0x0A);
  print("STORED IN MEMORY");
  beep(0x54);
  R6 = t2;
L3BBD:
  text_pos(0, 0x0E);
  print("LONG PRESS DOWN   TO CONTINUE   ");
  wait_key({R6,0xB2}, 0x0E);
  goto_state(&next_state);
}

/* 03BDC */
void state_rois(R6)
{
  screen_title(c:cB7E6, R6);
  text_pos(1, 2);
  print("ROI'S IN RANGE");
  text_pos(2, 3);
  if (p_range != 0) {
    print("0 - 3.0 MeV");
  } else {
    print("0 - 1.5 MeV");
  }
  text_pos(0, 6);
  print("#1 FROM:     ch");
  text_pos(0, 7);
  print("     TO:     ch");
  text_pos(0, 9);
  print("#2 FROM:     ch");
  text_pos(0, 0x0A);
  print("     TO:     ch");
  text_pos(0, 0x0C);
  print("#3 FROM:     ch");
  text_pos(0, 0x0D);
  print("     TO:     ch");
  i = 0;
  d62 = LO(i * 9);
  d65 = c[{LO(i * 9) * 2 - LO(i * 9) * 2 - CY((LO(i * 9) & 0x80)),0x32} + (LO(i * 9) + 0xD300)] - 1;
  d67 = c[{LO(i * 9) * 2 - LO(i * 9) * 2 - CY((LO(i * 9) & 0x80)),0x33} + (LO(i * 9) + 0xD300)];
  t1 = {LO(i * 9) * 2 - LO(i * 9) * 2 - CY((LO(i * 9) & 0x80)),0x33} + (LO(i * 9) + 0xD300);
  gfx_pos(d65, c[{LO(i * 9) * 2 - LO(i * 9) * 2 - CY((LO(i * 9) & 0x80)),0x33} + (LO(i * 9) + 0xD300)]);
  t2 = gfx_row(t1, DPH1DPL1, 3);
  j = 1;
  R5 = BYTE2(t2);
  while (1) {
    if ((c[{rlc(d62, C) - rlc(d62, C) - CY((d62 & 0x80)),0x34} + (d62 + 0xD300)] < j)) break;
    t3 = gfx_row({rlc(d62, C) - rlc(d62, C) - CY((d62 & 0x80)),0x34} + (d62 + 0xD300), DPH1DPL1, 0xFF);
    j++;
    R5 = BYTE2(t3);
  }
  t4 = rlc(d62, C) - rlc(d62, C) - CY((d62 & 0x80));
  gfx_show();
  key = 1;
  R6 = t4;
  while (1) {
    if (key != 0) {
      j = 0;
      while (1) {
        if (j >= 6) {
          break;
        }
        d62 = LO(j * 9);
        d65 = c[{LO(j * 9) * 2 - LO(j * 9) * 2 - CY((LO(j * 9) & 0x80)),0x32} + (LO(j * 9) + 0xD300)];
        d67 = c[{LO(j * 9) * 2 - LO(j * 9) * 2 - CY((LO(j * 9) & 0x80)),0x33} + (LO(j * 9) + 0xD300)];
        text_pos(d65, c[{LO(j * 9) * 2 - LO(j * 9) * 2 - CY((LO(j * 9) & 0x80)),0x33} + (LO(j * 9) + 0xD300)]);
        t5 = table_ptr(0, c:(0xD335 + {rlc(d62, C) - rlc(d62, C) - CY((d62 & 0x80)),d62}));
        x2130 = BYTE2(t5);
        x2131 = BYTE1(t5);
        x2132 = LO(t5);
        x2131_w += {LO(p_range * 4),HI(p_range * 4)};
        t6 = sprintf(&text_buf, "%3bu", *[x2130_p]);
        print(&text_buf);
        j++;
        R5 = BYTE2(t6);
      }
      d62 = LO(i * 9);
      d65 = c[{LO(i * 9) * 2 - LO(i * 9) * 2 - CY((LO(i * 9) & 0x80)),0x32} + (LO(i * 9) + 0xD300)];
      d67 = c[{LO(i * 9) * 2 - LO(i * 9) * 2 - CY((LO(i * 9) & 0x80)),0x33} + (LO(i * 9) + 0xD300)];
      key = 0;
      R6 = LO(i * 9) * 2 - LO(i * 9) * 2 - CY((LO(i * 9) & 0x80));
    }
    t7 = idle(R6, R5);
    if (key_count == 0) {
      R5 = BYTE2(t7);
      R6 = BYTE1(t7);
      continue;
    }
    t8 = key_get();
    key = t8;
    switch (t8) {
      case 0x10: case 0x11: goto L3E1B;
      case 0x12: case 0x13: goto L3DE6;
      case '0': goto L3E54;
      case '1': goto L3F86;
      case '2': goto L3E42;
      case '3': goto L3E30;
      case 0xB2: goto L409F;
      default: goto L40A8;
    }
L3DE6:
    gfx_pos(d65 - 1, d67);
    j = 0;
    while (1) {
      if ((c[{rlc(d62, C) - rlc(d62, C) - CY((d62 & 0x80)),0x34} + (d62 + 0xD300)] < j)) break;
      gfx_row({rlc(d62, C) - rlc(d62, C) - CY((d62 & 0x80)),0x34} + (d62 + 0xD300), DPH1DPL1, 0);
      j++;
    }
    gfx_show();
    goto L40A8;
L3E1B:
    text_pos(d65 + 1, d67);
    print("   ");
    goto L40A8;
L3E30:
    if ((0 < i)) {
      i--;
    } else {
      i = 5;
      goto L40A8;
L3E42:
      if ((i < 5)) {
        i++;
      } else {
        i = 0;
        goto L40A8;
L3E54:
        t9 = table_ptr(0, c:(0xD335 + {rlc(d62, C) - rlc(d62, C) - CY((d62 & 0x80)),d62}));
        x2130 = BYTE2(t9);
        x2131 = BYTE1(t9);
        x2132 = LO(t9);
        x2131_w += {LO(p_range * 4),HI(p_range * 4)};
        t10 = *[x2130_p] - c[{d62 * 2 - d62 * 2 - CY((d62 & 0x80)),0x3A} + (d62 + 0xD300)];
        *(x2130_p) = *[x2130_p] - c[{d62 * 2 - d62 * 2 - CY((d62 & 0x80)),0x3A} + (d62 + 0xD300)];
        R6 = c[{d62 * 2 - d62 * 2 - CY((d62 & 0x80)),0x38} + (d62 + 0xD300)];
        if (c[{d62 * 2 - d62 * 2 - CY((d62 & 0x80)),0x38} + (d62 + 0xD300)] >= t10) {
          if (*[x2130_p] >= c[{rlc(d62, c[{d62 * 2 - d62 * 2 - CY((d62 & 0x80)),0x38} + (d62 + 0xD300)] >= t10) - rlc(d62, c[{d62 * 2 - d62 * 2 - CY((d62 & 0x80)),0x38} + (d62 + 0xD300)] >= t10) - CY((d62 & 0x80)),0x39} + (d62 + 0xD300)]) goto L3EF9;
        }
        *(x2130_p) = R6;
L3EF9:
        x3E2B_w = i >> 1;
        roi_limit_from();
        if ((x[0xFE0C + p_range * 4] < x[0xFE13 + p_range * 4])) {
          x[0xFE13 + p_range * 4] = x[0xFE0C + p_range * 4];
        }
        roi_limit_from();
        if ((x[0xFE0B + p_range * 4] < x[&p_roi_to + p_range * 4])) {
          x[&p_roi_to + p_range * 4] = x[0xFE0B + p_range * 4];
        }
        roi_limit_from();
        goto L40A8;
L3F86:
        t11 = table_ptr(0, c:(0xD335 + {rlc(d62, C) - rlc(d62, C) - CY((d62 & 0x80)),d62}));
        x2130 = BYTE2(t11);
        x2131 = BYTE1(t11);
        x2132 = LO(t11);
        x2131_w += {LO(p_range * 4),HI(p_range * 4)};
        t12 = x2130_p;
        t13 = d62 * 2 - d62 * 2 - CY((d62 & 0x80));
        t14 = d62;
        sub_DF97(x2130_p, c[{d62 * 2 - d62 * 2 - CY((d62 & 0x80)),0x3A} + (d62 + 0xD300)]);
        if ((c[{t13,0x38} + (t14 + 0xD300)] < *[t12])) {
          *(t12) = c[{rlc(d62, c[{t13,0x38} + (t14 + 0xD300)] >= *[t12]) - rlc(d62, c[{t13,0x38} + (t14 + 0xD300)] >= *[t12]) - CY((d62 & 0x80)),0x39} + (d62 + 0xD300)];
        }
        x3E2B_w = i >> 1;
        roi_limit_to();
        if ((x[0xFE0B + p_range * 4] < x[&p_roi_to + p_range * 4])) {
          x[0xFE0B + p_range * 4] = x[&p_roi_to + p_range * 4];
        }
        roi_limit_to();
        if ((x[0xFE0C + p_range * 4] < x[0xFE13 + p_range * 4])) {
          x[0xFE0C + p_range * 4] = x[0xFE13 + p_range * 4];
        }
        roi_limit_to();
        goto L40A8;
L409F:
        goto_state(&next_state);
      }
    }
L40A8:
    sprintf(&msg_buf, "*C%c%c", 0, key);
    t15 = remote_send4(&msg_buf);
    if (key != 0x32) {
      if (key != 0x33) {
        R5 = BYTE2(t15);
        R6 = BYTE1(t15);
        continue;
      }
    }
    d62 = LO(i * 9);
    d65 = c[{LO(i * 9) * 2 - LO(i * 9) * 2 - CY((LO(i * 9) & 0x80)),0x32} + (LO(i * 9) + 0xD300)] - 1;
    d67 = c[{LO(i * 9) * 2 - LO(i * 9) * 2 - CY((LO(i * 9) & 0x80)),0x33} + (LO(i * 9) + 0xD300)];
    t16 = {LO(i * 9) * 2 - LO(i * 9) * 2 - CY((LO(i * 9) & 0x80)),0x33} + (LO(i * 9) + 0xD300);
    gfx_pos(d65, c[{LO(i * 9) * 2 - LO(i * 9) * 2 - CY((LO(i * 9) & 0x80)),0x33} + (LO(i * 9) + 0xD300)]);
    t17 = gfx_row(t16, DPH1DPL1, 3);
    j = 1;
    R5 = BYTE2(t17);
    while (1) {
      if ((c[{rlc(d62, C) - rlc(d62, C) - CY((d62 & 0x80)),0x34} + (d62 + 0xD300)] < j)) break;
      t18 = gfx_row({rlc(d62, C) - rlc(d62, C) - CY((d62 & 0x80)),0x34} + (d62 + 0xD300), DPH1DPL1, 0xFF);
      j++;
      R5 = BYTE2(t18);
    }
    t19 = rlc(d62, C) - rlc(d62, C) - CY((d62 & 0x80));
    gfx_show();
    R6 = t19;
  }
}

/* 04140  called from 3F06 3F43 3F80 */
void roi_limit_from()
{
  j = 0;
  while (1) {
    if (j >= 3) break;
    if ((x[p_range * 4 + 0xFE12 + j] < x[p_range * 4 + 0xFE0A + j])) {
      x[p_range * 4 + 0xFE0A + j] = x[p_range * 4 + 0xFE12 + j];
    }
    j++;
  }
}

/* 041AA  called from 401E 405C 409A */
void roi_limit_to()
{
  j = 0;
  while (1) {
    if (j >= 3) break;
    if ((x[p_range * 4 + 0xFE12 + j] < x[p_range * 4 + 0xFE0A + j])) {
      x[p_range * 4 + 0xFE12 + j] = x[p_range * 4 + 0xFE0A + j];
    }
    j++;
  }
}

/* 04215  ROI, counts, time, or the peak under the cursor  called from 2214 2613 282F */
R6 draw_info_lines()
{
  if (peak_count == 0) {
    j_w = peak_count + 0x0300;
    while (1) {
      if (i >= 3) break;
      if (cursor_ch >= x[p_range * 4 + 0xFE0A + i]) {
        if ((cursor_ch < x[p_range * 4 + 0xFE12 + i] + 1)) {
          j = i;
          break;
        }
      }
      i++;
    }
    text_pos(0, 0x0E);
    if (j == 3) {
      i = j ^ 3;
      sprintf(&text_buf, "RI#   0 ");
      print(&text_buf);
      if (cursor_counts_l != 0x000F423F) {
        if (cursor_counts_l >= 0x000F423F) goto L42C9;
      }
      goto L4348;
L42C9:
      t1 = sprintf(&text_buf, "CO%2lu.%02luM", cursor_counts_l / 0x000F4240, (cursor_counts_l - cursor_counts_l / 0x000F4240 * 0x000F4240) / 10000);
      R6 = HI(t1);
      goto L448B;
L4348:
      t2 = sprintf(&text_buf, "CO%6lu", cursor_counts_l);
      R6 = HI(t2);
      goto L448B;
    }
    sprintf(&text_buf, "RI#   %bu ", j + 1);
    print(&text_buf);
    if (x[&roi_counts + j * 4]_l != 0x000F423F) {
      if (x[&roi_counts + j * 4]_l >= 0x000F423F) goto L43BA;
    }
    goto L445C;
L43BA:
    t3 = sprintf(&text_buf, "CO%2lu.%02luM", x[&roi_counts + j * 4]_l / 0x000F4240, (x[&roi_counts + j * 4]_l - x[&roi_counts + j * 4]_l / 0x000F4240 * 0x000F4240) / 10000);
    R6 = HI(t3);
    goto L448B;
L445C:
    t4 = sprintf(&text_buf, "CO%6lu", x[&roi_counts + j * 4]_l);
    R6 = HI(t4);
L448B:
    print(&text_buf);
    return;
  }
  i = 0;
  text_pos(7, 2);
  A = spec_count;
  if (spec_count == 0) {
    A = x3DE6;
  }
  if (A != 0) {
    if (26.2) {
      sprintf(&text_buf, "%4u STOP", x218B_w);
    } else {
      sprintf(&text_buf, "%4u STOP", spec_count_w);
    }
  } else {
    if (26.2) {
      sprintf(&text_buf, "%4u STOP", x218B_w);
    } else {
      sprintf(&text_buf, "     STOP");
    }
  }
  print(&text_buf);
  text_pos(0, 0x0E);
  sprintf(&text_buf, "RI#   %bu ", i);
  print(&text_buf);
  if (cursor_counts_l != 0x000F423F) {
    if (cursor_counts_l >= 0x000F423F) goto L459C;
  }
  goto L461A;
L459C:
  sprintf(&text_buf, "CO%2lu.%02luM", cursor_counts_l / 0x000F4240, (cursor_counts_l - cursor_counts_l / 0x000F4240 * 0x000F4240) / 10000);
  goto L463D;
L461A:
  sprintf(&text_buf, "CO%6lu", cursor_counts_l);
L463D:
  print(&text_buf);
  text_pos(0, 0x0F);
  t5 = time_text();
  print(&text_buf);
  i = 0;
  R6 = HI(t5);
  while (1) {
    if (i >= peak_count) {
      break;
    }
    d4C = LO(int(x[&peak_ch + i * 4]_l +. 0.5f));
    if (cursor_ch == d4C) {
      if (nuclide_count == 0) {
        text_pos(8, 2);
        sprintf(&text_buf, "%4.0f keV", x[&peak_energy + i * 4]_l);
        print(&text_buf);
        if ((x[&peak_fwhm + i * 4]_l < 10f /*float*/)) {
          sprintf(&text_buf, "FW%4.1f%c AR%6.0f", x[&peak_fwhm + i * 4]_l, 0x25, x[&peak_area + i * 4]_l);
        } else {
          sprintf(&text_buf, "FW%4.0f%c AR%6.0f", x[&peak_fwhm + i * 4]_l, 0x25, x[&peak_area + i * 4]_l);
        }
        text_pos(0, 0x0E);
        print(&text_buf);
        text_pos(8, 0x0F);
        t6 = sprintf(&text_buf, "IN%6.0f", x[&peak_gross + i * 4]_l);
        print(&text_buf);
        return;
      }
      t7 = BYTE1(int(x[&peak_ch + i * 4]_l +. 0.5f));
      text_pos(8, 2);
      print("N.I.    ");
      d19 = 0;
      R6 = t7;
      while (1) {
        if (d19 >= nuclide_count) {
          goto L4901;
        }
        d1A = 0;
        while (1) {
          if (d1A >= 5) {
            break;
          }
          if (x[0xE002 + x[0x21C6 + d19 * 2]_w + {HI(d1A * 2),LO(d1A * 2)}]_w == 0) {
            R6 = HI(x[0x21C6 + d19 * 2]_w + {HI(d1A * 2),LO(d1A * 2)});
            break;
          }
          if ((x[0xE002 + x[0x21C6 + d19 * 2]_w + {HI(d1A * 2),LO(d1A * 2)}] < 0 /*signed*/)) {
            x20CD = 0xFF;
            R4R5 = x[0xE002 + x[0x21C6 + d19 * 2]_w + {HI(d1A * 2),LO(d1A * 2)}]_w;
            C = (x[0xE002 + x[0x21C6 + d19 * 2]_w + {HI(d1A * 2),LO(d1A * 2)}] < 0 /*signed*/);
          } else {
            x20CD = 1;
            R4R5 = x[0xE002 + x[0x21C6 + d19 * 2]_w + {HI(d1A * 2),LO(d1A * 2)}]_w;
            C = (x[0xE002 + x[0x21C6 + d19 * 2]_w + {HI(d1A * 2),LO(d1A * 2)}] < 0 /*signed*/);
          }
          energy_window({rlc(x20CD, C) - rlc(x20CD, C) - CY((x20CD & 0x80)),x20CD} * R4R5);
          R6 = x[0x125B + i * 4];
          if (x[&peak_energy + i * 4]_l >= float(win_low_w) /*float*/) {
            if (x[&peak_energy + i * 4]_l != float(win_high_w)) {
              R6 = x[0x125B + i * 4];
              if (x[&peak_energy + i * 4]_l >= float(win_high_w) /*float*/) goto L48F2;
            }
            text_pos(8, 2);
            t8 = x[0x21C6 + d19 * 2];
            print(x:(0xE00C + x[0x21C6 + d19 * 2]_w));
            d19 = nuclide_count;
            R6 = t8;
            break;
          }
L48F2:
          d1A++;
        }
        d19++;
      }
    }
    t9 = BYTE1(int(x[&peak_ch + i * 4]_l +. 0.5f));
    i++;
    R6 = t9;
  }
L4901:
}

/* 04902  counts in each region to 1F53..  called from 2211 27D0 */
void roi_sums()
{
  i = 0;
  while (1) {
    if ((3 < i)) {
      break;
    }
    x[&roi_counts + i * 4]_l = 0;
    if ((x[p_range * 4 + 0xFE0A + i] < x[p_range * 4 + 0xFE12 + i])) {
      j = x[p_range * 4 + 0xFE0A + i];
      while (1) {
        if ((x[p_range * 4 + 0xFE12 + i] < j)) break;
        x[&roi_counts + i * 4]_l = x[&roi_counts + i * 4]_l + x[j * 2 + 5]_w;
        j++;
      }
    }
    i++;
  }
}

/* 049D0  called from 1EEA 7468 */
void spectrum_clear()
{
  R6R7 = 0x0200;
  DPHDPL = 5;
  A = 0;
  while (1) {
    x[DPHDPL] = A;
    t1 = R7 - 1 != 0;
    DPHDPL = DPHDPL + 1;
    R7 = R7 - 1;
    if (t1) continue;
    t2 = R6 - 1 != 0;
    R6 = R6 - 1;
    if (t2) continue;
  }
}

/* 049E7  new gain from the Cs peak channel; 1 = not possible  called from 7677 */
R7 gain_adjust()
{
  if (this_ch_l != 10f) {
    if (this_ch_l >= 10f /*float*/) goto L4A02;
  }
  goto L4AFE;
L4A02:
  if ((this_ch_l < 256f /*float*/)) {
    if (p_range == 0) {
      x1471_l = 110f;
    } else {
      x1471_l = 55f;
    }
    x21EE_l = x1471_l /. this_ch_l;
    x21EE_l = (122f +. gain_f_l) *. x21EE_l;
    x21EE_l = x21EE_l -. 122f;
    gain_f_l = x21EE_l;
    if (gain_f_l >= 10f /*float*/) {
      if (gain_f_l == 250f) goto L4ACC;
      if ((gain_f_l < 250f /*float*/)) goto L4ACC;
    }
    return 1;
L4ACC:
    gain = LO(int(0.5f +. gain_f_l));
    gain_f_l = float(LO(int(0.5f +. gain_f_l)));
    dac_write(0x2113, gain);
    return 0;
  }
L4AFE:
  return 1;
}

/* 04B01  line energy R6:R7 to 1F6B (low) and 1F42 (high)  called from 2E0C 3498 4875 */
void energy_window(R6R7)
{
  x3E2D = R6;
  x3E2E = R7;
  R4R5 = x3E2D_w;
  if ((x3E2D_w < 0x0064 /*signed*/)) {
    x1CE3_l = 0.15f;
  }
  if (R4R5 >= 0x0064 /*signed*/) {
    if ((R4R5 < 0x012C /*signed*/)) {
      x1CE3_l = 0.04f;
    }
  }
  if (R4R5 >= 0x012C /*signed*/) {
    if ((R4R5 < 0x07D0 /*signed*/)) {
      x1CE3_l = 0.03f;
    }
  }
  if (R4R5 >= 0x07D0 /*signed*/) {
    x1CE3_l = 0.03f;
  }
  x13E9_l = float(R4R5);
  x1CE3_l = x1CE3_l *. x13E9_l;
  win_low = BYTE1(int(x13E9_l -. x1CE3_l));
  x1F6C = LO(int(x13E9_l -. x1CE3_l));
  win_high = BYTE1(int(x1CE3_l +. x13E9_l));
  x1F43 = LO(int(x1CE3_l +. x13E9_l));
  if (x3E2D_w >= 0x07D0 /*signed*/) {
    t1 = carry(x1F43, LO(int(x1CE3_l)));
    x1F43 += LO(int(x1CE3_l));
    win_high += BYTE1(int(x1CE3_l)) + CY(t1);
  }
}

/* 04BFD  called from 3751 38D2 */
void store_times()
{
  if (p_ana_livetime != 0) {
    x21F4_l = x3E06_l;
    x1F40_w = seconds_w;
    return;
  }
  x21F4_l = 1000;
  x21F4_l = x21F4_l * seconds_w;
  d51_l = x3E06_l;
  d51_l = x3E06_l + 500;
  d54 = LO((x3E06_l + 500) / 1000);
  d53 = BYTE1((x3E06_l + 500) / 1000);
  d52 = BYTE2((x3E06_l + 500) / 1000);
  d51 = BYTE3((x3E06_l + 500) / 1000);
  x1F40 = BYTE1((x3E06_l + 500) / 1000);
  x1F41 = LO((x3E06_l + 500) / 1000);
}

/* 04C83  called from 1EBF 27C4 464D */
R6 time_text()
{
  if (p_ana_livetime != 0) {
    t1 = sprintf(&text_buf, "CT%5u ST %5u", seconds_w, p_ana_time_w);
    return;
  }
  t2 = sprintf(&text_buf, "LT%5u ST %5u", seconds_w, p_ana_time_w);
}

/* 04CE7  called from 3581 36FD */
void fwhm_text(R3R2R1)
{
  x3E2F = R3;
  x3E30 = R2;
  x3E31 = R1;
  if ({*[R3R2R1],*[R3R2R1 + 1]_p} >= 10f /*float*/) {
    sprintf(&text_buf, "%3.0f", {*[x3E2F_p],*[x3E2F_p + 1]_p});
    return;
  }
  sprintf(&text_buf, "%3.1f", {*[x3E2F_p],*[x3E2F_p + 1]_p});
}

/* 04D5D  called from 35A7 3729 */
R5R6 area_text(R3R2R1)
{
  x3E32 = R3;
  x3E33 = R2;
  x3E34 = R1;
  if (({*[R3R2R1],*[R3R2R1 + 1]_p} < 1000000f /*float*/)) {
    t1 = sprintf(&text_buf, "%7.0f", {*[x3E32_p],*[x3E32_p + 1]_p});
    return t1;
  }
  t2 = sprintf(&text_buf, "%6.0fk", {*[x3E32_p],*[x3E32_p + 1]_p} /. 1000f);
  return t2;
}

/* 04DE1  called from 2629 2767 */
R4R5R6R7 channel_to_energy(R4R5R6R7)
{
  x3E35_l = R4R5R6R7;
  if (p_range == 0) {
    x3E35_l = x3E35_l /. 2f;
  }
  x14AA_l = p_e0_l;
  x14AA_l = x14AA_l +. x3E35_l *. p_e1_l;
  x14AA_l = x14AA_l +. x3E35_l *. p_e2_l *. x3E35_l;
  if ((x14AA_l < 0 /*float*/)) {
    x14AA_l = 0;
  }
  return x14AA_l;
}

/* 05103 */
void state_survey(R6, R0)
{
  if (p_survey_output != 1) {
    if (p_survey_output == 2) goto L5127;
    if (p_survey_output == 0) {
      screen_title(c:cB8F2, R6);
    }
  } else {
    screen_title(c:cC046, R6);
    goto L5130;
L5127:
    screen_title(c:cBFC0, R6);
  }
L5130:
  range_set(0);
  slave_reset();
  i = 0;
  while (1) {
    if (i >= 0x80) break;
    pixel_set(DPHDPL, i, 0x7F);
    pixel_set(DPHDPL, i, 0x40);
    i++;
  }
  i = 0x41;
  while (1) {
    if (i >= 0x7F) break;
    pixel_set(DPHDPL, 0, i);
    pixel_set(DPHDPL, 0x7F, i);
    i++;
  }
  gfx_show();
  text_pos(0x0D, 5);
  print("cps");
  text_pos(0x0C, 2);
  print("MEAS");
  i = 0;
  while (1) {
    if (i >= 0x3C) break;
    x[0x3D3C + i * 2]_w = 0;
    if ((i < 0x0B)) {
      x[0x3DC9 + i * 2]_w = 0;
    }
    i++;
  }
  x14C1 = 0;
  x14C9 = 0;
  x3DDF_l = 0;
  x3DFE_l = 0;
  x3DE7_l = 0;
  x3DFA_w = 0x03E8;
  x1CFC_l = 0;
  x1F3A = 5;
  x2184 = 1;
  x14C0 = 9;
  seconds_w = 0;
  d4C = 0;
  key_flush();
  t1 = slave_hello();
  key = t1;
  slave_cmd(0x4C);
  t2 = slave_read(1);
  t3 = t2 + key;
  key = t2 + key;
  R6 = 0;
  if (t3 != 0) {
    gfx_pos(1, 4);
    gfx_bitmap(DPH1DPL1, c:cC221);
    gfx_pos(9, 4);
    gfx_bitmap(DPH1DPL1, c:cB09E);
    gfx_show();
    sprintf(&msg_buf, "*!%c%c", 0, 1);
    t4 = remote_send4(&msg_buf);
    beep(0x54);
    wait_key({BYTE1(t4),0xB2}, BYTE2(t4));
    t5 = goto_state(&next_state);
    R6 = HI(t5);
  }
  clock_read();
  if (p_survey_output != 2) {
    if (p_survey_output != 1) {
      goto L5382;
    }
    sound_on();
    rec_end_p = x[{LO(rec_count * 3) + HI(x21B4 * 3 + 0x2583),x21B4 * 3 + 0x83}]_p;
    if ((x[{LO(rec_count * 3) + HI(x21B4 * 3 + 0x2583),x21B4 * 3 + 0x83} + 1]_w < 0xFDE7)) {
      EX1 = 0;
      header_store(0x53);
      x[{LO(rec_count * 3) + HI(x21B4 * 3 + 0x2586),x21B4 * 3 + 0x86}]_p = rec_end_p;
      t6 = x21B4 + 1;
      x21B4++;
      R6 = rec_count;
      if (t6 == 0) {
        rec_count++;
      }
      t7 = carry(x3D1D, 0x15);
      x3D1D += 0x15;
      survey_bytes += CY(t7);
      20.4 = 1;
      EX1 = 1;
      goto L5385;
    }
    20.4 = 0;
    t8 = rec_count;
    text_pos(5, 7);
    print("MF");
    gfx_pos(0, 0);
    gfx_bitmap(DPH1DPL1, c:cB8F2);
    gfx_show();
    beep(0x42);
    R6 = t8;
    goto L5385;
  }
  com_on();
  header_build(0, 0x53);
  t9 = com_send(0x002F, &out_buf);
  com_wait_tx();
  p_survey_sound = 0;
  R6 = HI(t9);
  goto L5385;
L5382:
  sound_on();
L5385:
  beep_left = 0;
  ana_running = 0;
  clock_on = 1;
  21.7 = 0;
  23.7 = 0;
  slave_first_done = 0;
  dose_running = 1;
  23.0 = 1;
  while (1) {
    if (21.7) {
      x3DDF_l = x3DDF_l * 1000;
      x3DDF_l = x3DDF_l / x1CFC_l;
      if ((x3DDF_l < 65536)) {
        cps_w = x3DE1_w;
        24.4 = 0;
        C = (x3DDF_l < 65536);
      } else {
        cps_w = 0xFFFF;
        24.4 = 1;
        C = (x3DDF_l < 65536);
      }
      x3DDF_l = 0;
      x[0x3D3C + {rlc(x14C1, C) - rlc(x14C1, C) - CY((x14C1 & 0x80)),x14C1} * 2]_w = cps_w;
      x1CFC_l = 0;
      cps_max_w = 0;
      d5A_w = 0;
      while (1) {
        if (d5A_w >= 0x003C /*signed*/) break;
        if ((cps_max_w < x[0x3D3C + d5A_w * 2]_w)) {
          cps_max_w = x[0x3D3C + d5A_w * 2]_w;
        }
        d5B++;
        if (d5B == 0) {
          d5A++;
        }
      }
      if (23.0) {
        t10 = carry(x20CA, x20CA);
        x20CA = x20CA * 2;
        cps_max = rlc(cps_max, t10);
        if (p_survey_sound != 0) {
          if (p_survey_sound == 1) {
            x13E9_l = float(cps_w);
            t11 = sub_EE49(x13E9_l /. 20f, 0x13EC, R2);
            x13E9_l = t11;
            x3DFA = BYTE1(int(2f *. x13E9_l));
            x3DFB = LO(int(2f *. x13E9_l));
            t12 = carry(x3DFB, LO(cps_w / 0x0014));
            x3DFB += LO(cps_w / 0x0014);
            x3DFA += HI(cps_w / 0x0014) + CY(t12);
          } else {
            x3DFA_w = p_survey_sound / 0x14;
          }
          if ((x3DFA_w < 0x00FA)) {
            x21F9_l = 1950f;
            x21F9_l = x21F9_l /. float(0x03E8 - x3DFA_w);
            x21FF_l = 50f;
            x21FF_l = x21FF_l -. float(x3DFA_w) *. x21F9_l;
            sound_on();
          }
        }
      }
      A = p_survey_scale;
      if (p_survey_scale == 0) {
        A = xFE28;
      }
      if (A == 0) {
        i = A;
        while (1) {
          if (i >= 0x0A) {
            goto L56A8;
          }
          if ((cps_max_w < c[0xCCB9 + i * 2]_w)) {
            if ((x14C0 < i)) {
              x38BB_w = c[0xCCB9 + i * 2]_w;
              x14C0 = i;
              goto L56A8;
            }
            if (x14C0 == i) {
              x38BB_w = c[0xCCB9 + i * 2]_w;
              goto L56A8;
            }
            if ((i < x14C0)) {
              if ((cps_max_w * 2 < c[0xCCB9 + i * 2]_w)) {
                x38BB_w = c[0xCCB9 + i * 2]_w;
                x14C0 = i;
                goto L56A8;
              }
            }
            x38BB_w = c[0xCCB9 + i * 2]_w;
          }
          i++;
        }
      }
      i = 0;
      while (1) {
        if (i >= 0x0A) break;
        R6R7 = c[0xCCB9 + i * 2]_w;
        A = p_survey_scale ^ c[0xCCB9 + i * 2];
        if (p_survey_scale == c[0xCCB9 + i * 2]) {
          A = xFE28 ^ R7;
        }
        if (A == 0) {
          x38BB = R6;
          x38BC = R7;
          break;
        }
        i++;
      }
L56A8:
      text_pos(0x0C, 7);
      memcpy(0x2402, 5);
      print(&text_buf);
      survey_frame();
      if (p_survey_alarm_w != 0) {
        if ((p_survey_alarm_w < x38BB_w)) {
          if (p_survey_sound == 0) {
            t13 = x2184 + 1;
            x2184++;
            R6R7 = p_survey_alarm_w;
            if ((3 < t13 /*signed*/)) {
              x2184 = 0;
            }
            d51_l = 0;
            d54 = R7;
            d51_p = R6;
            t14 = 126 * d51_l / x38BB_w;
            d54 = LO(126 * d51_l / x38BB_w);
            d53 = BYTE1(t14);
            d52 = BYTE2(t14);
            d51 = BYTE3(t14);
            d65 = LO(t14);
            d5A_w = 0x0042;
            while (1) {
              if (d5A_w >= 0x007C /*signed*/) break;
              pixel_set(0x2184, d65, x2184 + d5B);
              t15 = carry(4, d5B);
              d5B += 4;
              d5A += CY(t15);
            }
          }
        }
      }
      t16 = x14C1 + 1;
      x14C1++;
      if ((0x3B < t16 /*signed*/)) {
        x14C1 = 0;
        x14C9 = 0x3B;
      } else {
        x14C9 = x14C1 - 1;
      }
      d51_l = cps_w;
      t17 = BYTE3(126 * d51_l / x38BB_w);
      t18 = BYTE1(126 * d51_l / x38BB_w);
      t19 = BYTE2(126 * d51_l / x38BB_w);
      d54 = LO(126 * d51_l / x38BB_w);
      d53 = t18;
      d52 = t19;
      d51 = t17;
      R6 = d53;
      if (d51_l != 126) {
        if (d51_l >= 126) {
          d65 = 0x7E;
          text_pos(9, 7);
          print("OVF");
        }
      } else {
        d65 = d54;
        text_pos(9, 7);
        print("   ");
      }
      i = 0x41;
      while (1) {
        if ((0x43 < i)) break;
        j = 0;
        while (1) {
          if ((d65 < j)) break;
          pixel_set(DPHDPL, j, i);
          j++;
        }
        i++;
      }
      d62 = 0;
      d5C_w = 0x2710;
      d67 = 2;
      if (slave_err != 0) {
        gfx_pos(1, 4);
        gfx_bitmap(DPH1DPL1, c:cC221);
        gfx_pos(9, 4);
        gfx_bitmap(DPH1DPL1, c:cB09E);
        sprintf(&msg_buf, "*!%c%c", 0, 1);
        t20 = remote_send4(&msg_buf);
        gfx_show();
        beep(0x42);
        dose_running = 0;
        R6 = HI(t20);
        break;
      }
      if ((cps_w < 2)) {
        if (!23.0) {
          gfx_pos(1, 4);
          gfx_bitmap(DPH1DPL1, c:cC221);
          gfx_pos(9, 4);
          gfx_bitmap(DPH1DPL1, c:cB0E2);
          sprintf(&msg_buf, "*!%c%c", 0, 3);
          t21 = remote_send4(&msg_buf);
          R6 = HI(t21);
        }
      } else {
        if (p_survey_output != 2) {
          if (p_survey_output != 1) {
            goto L5A74;
          }
          if (!20.4) {
            goto L5A74;
          }
          if ((x2413_w < 0xFFFB)) {
            x21AC_p = &cps;
            x2413_w = x2413_w;
            bank0_write(*[x21AC_p + 1], ?(), ?());
            x2413_w = x2413_w;
            bank0_write(*[x21AC_p], ?(), ?());
            x2413_w = x2413_w;
            bank0_write(0, ?(), ?());
            x2413_w = x2413_w;
            bank0_write(0, ?(), ?());
            x[{LO(rec_count * 3) + HI(x21B4 * 3 + 0x2583),x21B4 * 3 + 0x83}]_p = rec_end_p;
            t22 = carry(x3D1D, 4);
            x3D1D += 4;
            survey_bytes += CY(t22);
            R6 = rec_count;
            goto L5A74;
          }
          20.4 = 0;
          text_pos(5, 7);
          print("MF");
          gfx_pos(0, 0);
          gfx_bitmap(DPH1DPL1, c:cB8F2);
          gfx_show();
          beep(0x42);
          goto L5A74;
        }
        x21AC_p = &cps;
        t23 = checksum ^ x218E;
        checksum = checksum ^ x218E;
        checksum = cps ^ t23;
        checksum = cps ^ t23;
        checksum = cps ^ t23;
        out_buf = x218E;
        x1D06 = cps;
        x1D07_w = 0;
        t24 = com_send(4, &out_buf);
        com_wait_tx();
        R6 = HI(t24);
L5A74:
        gfx_pos(0, 4);
        if (24.4) {
          gfx_bitmap(DPH1DPL1, c:cB214);
        }
        d65 = 0;
        while (1) {
          if (d65 >= 5 /*signed*/) {
            break;
          }
          gfx_pos(d67, 4);
          d67++;
          d67++;
          d5A_w = cps_w / d5C_w;
          if (d5A_w == 0) {
            if (d62 == 0) {
              if (d65 != 4) goto L5ADF;
            }
          }
          d62 = 1;
          gfx_bitmap(DPH1DPL1, c:(0xB07C + d5A_w * 0x0022));
L5ADF:
          t25 = (x218E < d5B * d5D);
          x218E = x218E - d5B * d5D;
          cps = cps - HI(d5A_w * d5C_w) - CY(t25);
          t26 = d5C_w /s 0x000A;
          d5C = HI(d5C_w /s 0x000A);
          d5D = LO(t26);
          d65++;
          R6 = HI(t26);
        }
      }
      i = 0;
      while (1) {
        if (i >= 0x3C) {
          break;
        }
        d51_l = 0;
        d51_l = x[0x3D3C + {rlc(x14C9, i < 0x3C) - rlc(x14C9, i < 0x3C) - CY((x14C9 & 0x80)),x14C9} * 2]_w;
        t27 = x14C9 - 1;
        x14C9--;
        if ((t27 < 0 /*signed*/)) {
          x14C9 = 0x3B;
        }
        t28 = BYTE3(126 * d51_l / x38BB_w);
        t29 = BYTE1(126 * d51_l / x38BB_w);
        t30 = BYTE2(126 * d51_l / x38BB_w);
        d54 = LO(126 * d51_l / x38BB_w);
        d53 = t29;
        d52 = t30;
        d51 = t28;
        C = (d51_l < 126);
        if (d51_l != 126) {
          if (!C) {
            d65 = 0x7E;
          }
        } else {
          d65 = d54;
        }
        if (i == 0) {
          x38CF = rlc(d65, C) - rlc(d65, C) - CY((d65 & 0x80));
          x38D0 = d65;
          C = borrow(rlc(d65, C), rlc(d65, C));
        }
        t31 = x38CF_w >= {rlc(d65, C) - rlc(d65, C) - CY((d65 & 0x80)),d65};
        C = x38CF_w >= {rlc(d65, C) - rlc(d65, C) - CY((d65 & 0x80)),d65};
        if (!t31) {
          d62 = x38D0;
          DPHDPL = 0x38D0;
          while (1) {
            C = d65 >= d62 /*signed*/;
            if ((d65 < d62 /*signed*/)) break;
            pixel_set(DPHDPL, d62, i + 0x43);
            d62++;
          }
        }
        t32 = {rlc(d65, C) - rlc(d65, C) - CY((d65 & 0x80)),d65} >= x38CF_w;
        C = ({rlc(d65, C) - rlc(d65, C) - CY((d65 & 0x80)),d65} < x38CF_w);
        if (!t32) {
          d62 = d65;
          while (1) {
            t33 = (x38CF_w < {rlc(d62, C) - rlc(d62, C) - CY((d62 & 0x80)),d62});
            C = x38CF_w >= {rlc(d62, C) - rlc(d62, C) - CY((d62 & 0x80)),d62};
            if (t33) break;
            pixel_set(0x38D0, d62, i + 0x43);
            d62++;
          }
        }
        R6 = rlc(d65, C) - rlc(d65, C) - CY((d65 & 0x80));
        C = (d65 < x38D0);
        if (d65 == x38D0) {
          C = (R6 < x38CF);
          if (R6 == x38CF) {
            pixel_set(0x38D0, d65, i + 0x43);
          }
        }
        x38CF = rlc(d65, C) - rlc(d65, C) - CY((d65 & 0x80));
        x38D0 = d65;
        i++;
      }
      gfx_show();
      21.7 = 0;
      23.0 = 0;
    }
    if (22.1) {
      22.1 = 0;
      if (p_survey_sound != 0) {
        if (p_survey_output != 2) goto L5CC3;
      }
      R6 = p_survey_alarm;
      if (p_survey_alarm_w != 0) {
        t34 = x3DE7_l == {R6,xFE2C};
        R6 = x3DE9;
        if (!t34) {
          if (x3DE7_l >= {R6,xFE2C}) {
            text_pos(6, 2);
            print("ALARM");
            if (p_survey_output != 2) {
              if (!remote) {
                sound_on();
                RCAP2L = 0x00F5;
                TR2 = 1;
                26.0 = 1;
              }
            }
            d61 = 0x0C;
          }
        }
      }
    }
L5CC3:
    if (d61 == 0) {
      d61 = 0x78;
      text_pos(6, 2);
      if (p_survey_sound == 0) {
        print("     ");
        if (26.0) {
          sound_off();
          26.0 = 0;
        }
      }
    }
    if (23.7) {
      if (p_survey_sound != 0) {
        if (p_survey_output != 2) {
          if (!remote) {
            if (!23.0) {
              23.7 = 0;
              if (x3DF7 == 0x0A) {
                x3DF7 = 0;
              }
              t35 = x3DF7;
              x3DF7++;
              x[0x3DC9 + t35 * 2]_w = x21A6_w;
              d56_l = 0;
              i = 0;
              while (1) {
                if (i >= 0x0B) break;
                t36 = BYTE3(d56_l + x[0x3DC9 + i * 2]_w);
                t37 = HI(d58_w + x[0x3DC9 + i * 2]_w);
                t38 = BYTE2(d57_p + x[0x3DC9 + i * 2]_w);
                d59 += x[0x3DCA + i * 2];
                d58 = t37;
                d57 = t38;
                d56 = t36;
                i++;
              }
              t39 = d56_l;
              sub_EFC2(11);
              d59 = LO(t39);
              d58 = BYTE1(t39);
              d57 = BYTE2(t39);
              d56 = BYTE3(t39);
              R6 = d58;
              if (d56_l != x3DFA_w) {
                if (d56_l >= x3DFA_w /*signed*/) goto L5DC4;
              }
              goto L5EB8;
L5DC4:
              TR2 = 1;
              if ((d56_l < 1000 /*signed*/)) {
                x13E9_l = float(d56_l);
                x13E9_l = x13E9_l *. x21F9_l;
                x13E9_l = x13E9_l +. x21FF_l;
                d54 = LO(int(x13E9_l));
                d53 = BYTE1(int(x13E9_l));
                d52 = BYTE2(int(x13E9_l));
                d51 = BYTE3(int(x13E9_l));
                R6 = d53;
                if (d51_l != 46) {
                  if (d51_l >= 46) {
                    d56_l = 2.903503f;
                    t40 = d56_l;
                    sub_EFC2(d51_l);
                    d59 = LO(t40);
                    d58 = BYTE1(t40);
                    d57 = BYTE2(t40);
                    d56 = BYTE3(t40);
                    d59 = LO(t40);
                    d58 = HI({BYTE1(t40),LO(t40)});
                    d57 = BYTE2({BYTE2(t40),BYTE1(t40),LO(t40)} + 0x010000);
                    d56 = BYTE3(t40 + 65536);
                    d5E = HI({BYTE1(t40),LO(t40)});
                    d5F = LO(t40);
                    RCAP2L = d5F;
                    RCAP2H = d5E;
                    R6 = HI({BYTE1(t40),LO(t40)});
                    goto L5EBC;
                  }
                }
                TR2 = 0;
                P1.0 = 0;
                goto L5EBC;
              }
              RCAP2L = timer55 - 8;
              R6 = d58;
              if (timer55 == 0) {
                timer55 = 7;
              }
              TR2 = 1;
              goto L5EBC;
L5EB8:
              TR2 = 0;
              P1.0 = 0;
            }
          }
        }
      }
    }
L5EBC:
    if (key_count != 0) {
      t41 = key_get();
      key = t41;
      if (key == 0xB2) {
        dose_running = 0;
      }
    }
    if (!dose_running) break;
  }
  if (p_survey_output == 2) {
    out_buf = checksum;
    t42 = com_send(1, &out_buf);
    com_wait_tx();
    R6 = HI(t42);
  }
  com_off();
  if (26.0) {
    sound_off();
    26.0 = 0;
  }
  dose_running = 0;
  slave_first_done = 0;
  slave_cmd(0x53);
  text_pos(0x0C, 2);
  print("STOP");
  key_flush();
  IE1 = 0;
  EX1 = 1;
  R5 = 2;
  if (p_survey_output != 2) {
    sound_off();
  }
  wait_key({R6,0xB2}, R5);
  clock_on = 0;
  goto_state(&next_state);
}

/* 05F61 */
void state_dose_meter(R0)
{
  t1 = range_set(1);
  slave_reset();
  memcpy(0x1C02, 5);
  x21BA_l = 100f;
  x21BE_l = 0.875f;
  x21C2_l = 1f;
  if (p_dose_output != 1) {
    if (p_dose_output == 2) goto L5FBA;
    if (p_dose_output == 0) {
      screen_title(c:cB9FE, HI(t1));
    }
  } else {
    screen_title(c:cC152, HI(t1));
    goto L5FC3;
L5FBA:
    screen_title(c:cC0CC, HI(t1));
  }
L5FC3:
  t2 = clock_seconds();
  time_now_l = t2;
  t3 = stab_timeout_check();
  if (t3 != 0xB2) {
    next_state_p = 0x540000;
    x1F46 = 1;
    goto_state(&next_state);
  }
  gfx_pos(7, 4);
  gfx_bitmap(DPH1DPL1, c:cB07C);
  gfx_pos(7, 0x0C);
  gfx_bitmap(DPH1DPL1, c:cB07C);
  gfx_show();
  text_pos(0x0C, 2);
  print("MEAS");
  clock_on = 1;
  key_flush();
  clock_read();
  text_pos(0, 9);
  sprintf(&text_buf, "TOTAL FROM %2bx:%02bx", x210E, x210D);
  print(&text_buf);
  x20F6_l = 0;
  x1CE7 = 0;
  t4 = slave_hello();
  key = t4;
  slave_cmd(0x4C);
  t5 = slave_read(1);
  t6 = t5 + key;
  key = t5 + key;
  if (t6 != 0) {
    d5A_w = 0;
    while (1) {
      if (d5A_w >= 0x000A /*signed*/) break;
      gfx_pos(d5B, 4);
      gfx_bitmap(DPH1DPL1, c:cB1D0);
      d5B++;
      if (d5B == 0) {
        d5A++;
      }
    }
    gfx_pos(1, 4);
    gfx_bitmap(DPH1DPL1, c:cC221);
    gfx_pos(9, 4);
    gfx_bitmap(DPH1DPL1, c:cB09E);
    gfx_show();
    sprintf(&msg_buf, "*!%c%c", 0, 1);
    t7 = remote_send4(&msg_buf);
    beep(0x54);
    wait_key({BYTE1(t7),0xB2}, BYTE2(t7));
    goto_state(&next_state);
  }
  x1F8B = p_dose_period;
  if (p_dose_average != 0) {
    p_dose_period = 1;
    x210B = 0;
    i = p_dose_samples;
    while (1) {
      i--;
      x[0x20CE + i * 4]_l = 0;
      if (i != 0) continue;
    }
  }
  i = 0;
  while (1) {
    if (i >= 5) break;
    x[0x1CE8 + i * 4]_l = 0;
    i++;
  }
  x1D04 = 0;
  x1F39 = 0;
  x21F8 = p_ana_livetime;
  p_ana_livetime = 1;
  if (p_dose_output != 1) {
    if (p_dose_output != 2) {
      C = (i < 5);
      goto L6266;
    }
    rec_end_p = x[{LO(rec_count * 3) + HI(x21B4 * 3 + 0x2583),x21B4 * 3 + 0x83}]_p;
    if ((x[{LO(rec_count * 3) + HI(x21B4 * 3 + 0x2583),x21B4 * 3 + 0x83} + 1]_w < 0xFDE7)) {
      EX1 = 0;
      header_store(0x44);
      x[{LO(rec_count * 3) + HI(x21B4 * 3 + 0x2586),x21B4 * 3 + 0x86}]_p = rec_end_p;
      t8 = x21B4 + 1;
      x21B4++;
      if (t8 == 0) {
        rec_count++;
      }
      t9 = carry(x3DE4, 0x15);
      x3DE4 += 0x15;
      t10 = carry(dose_bytes, 0);
      dose_bytes += CY(t9);
      20.4 = 1;
      EX1 = 1;
      C = t10;
      goto L6266;
    }
    20.4 = 0;
    text_pos(6, 2);
    print("MF");
    gfx_pos(0, 0);
    gfx_bitmap(DPH1DPL1, c:cB9FE);
    gfx_show();
    beep(0x42);
    goto L6266;
  }
  com_on();
  header_build(0, 0x44);
  com_send(0x002F, &out_buf);
  com_wait_tx();
L6266:
  x3DFC_w = p_ana_time_w;
  y_scale = 0;
  p_ana_time_w = 2;
  t11 = dac_write(0x2113, gain);
  23.0 = 1;
  23.4 = 0;
  slave_first_done = 0;
  ana_running = 1;
  second_flag = 0;
  R6 = HI(t11);
  while (1) {
    key = 0;
    while (1) {
      if (!23.4) continue;
    }
    while (1) {
      if (!ana_running) {
        break;
      }
      if (slave_err != 0) {
        ana_running = 0;
        slave_first_done = 0;
        slave_cmd(0x53);
        key_flush();
        d5A_w = 0;
        while (1) {
          if (d5A_w >= 0x000A /*signed*/) break;
          gfx_pos(d5B, 4);
          gfx_bitmap(DPH1DPL1, c:cB1D0);
          d5B++;
          if (d5B == 0) {
            d5A++;
          }
        }
        gfx_pos(1, 4);
        gfx_bitmap(DPH1DPL1, c:cC221);
        gfx_pos(9, 4);
        gfx_bitmap(DPH1DPL1, c:cB09E);
        gfx_show();
        key_flush();
        IE1 = 0;
        EX1 = 1;
        p_ana_time_w = x3DFC_w;
        p_dose_period = x1F8B;
        sprintf(&msg_buf, "*!%c%c", 0, 1);
        t12 = remote_send4(&msg_buf);
        com_off();
        beep(0x54);
        p_ana_livetime = x21F8;
        wait_key({BYTE1(t12),0xB2}, BYTE2(t12));
        t13 = goto_state(&next_state);
        R6 = HI(t13);
        goto L6FE4;
      }
      if (23.0) {
        23.0 = 0;
        x1F67 = 0;
        24.5 = 0;
        x3E02_l = pulses_total_l;
        x247B_l = 0;
        R6 = x220F;
      } else {
        x21AF_l = 0;
        x1F6D_l = 0;
        d5A_w = 2;
        while (1) {
          if (d5A_w >= 5 /*signed*/) break;
          x1F6D_l += x[0x2211 + d5A_w * 2]_w;
          d5B++;
          if (d5B == 0) {
            d5A++;
          }
        }
        d5A_w = 5;
        while (1) {
          if (d5A_w >= 0x00FF /*signed*/) {
            break;
          }
          x1F6D_l += x[0x2211 + d5A_w * 2]_w;
          d56_l = x[0x2211 + d5A_w * 2]_w;
          if (p_dose_unit == 2) {
            d59 = x[0x2212 + d5A_w * 2] * c[0xD700 + d5A_w * 2];
            d58 = BYTE1({d56,d57,x[0x2211 + d5A_w * 2],x[0x2212 + d5A_w * 2]} * c[0xD6FF + d5A_w * 2]_w);
            t14 = BYTE3({d56,d57,x[0x2211 + d5A_w * 2],x[0x2212 + d5A_w * 2]} * c[0xD6FF + d5A_w * 2]_w);
            d57 = BYTE2({d56,d57,x[0x2211 + d5A_w * 2],x[0x2212 + d5A_w * 2]} * c[0xD6FF + d5A_w * 2]_w);
            d56 = t14;
          } else {
            t15 = BYTE3(d56_l * c[0xD501 + d5A_w * 2]_w);
            t16 = BYTE1(d56_l * c[0xD501 + d5A_w * 2]_w);
            t17 = BYTE2(d56_l * c[0xD501 + d5A_w * 2]_w);
            d59 = d59 * c[0xD502 + d5A_w * 2];
            d58 = t16;
            d57 = t17;
            d56 = t15;
          }
          x21AF_l = x21AF_l +. float(d56_l);
          d5B++;
          if (d5B == 0) {
            d5A++;
          }
        }
        if (p_dose_unit == 2) {
          x21AF_l = x21AF_l *. x[0x21BA + p_dose_unit * 4]_l;
          x21AF_l = x21AF_l *. 3.6f;
        } else {
          x21AF_l = x21AF_l *. (x[0x21BA + p_dose_unit * 4]_l *. p_nai_dose_l);
          x21AF_l = x21AF_l /. 100f;
        }
        x21AF_l = x21AF_l /. float(dead_time_w);
        x2114_l = float(x1F6D_l);
        x2114_l = x2114_l *. 1.5e-05f;
        x2114_l = 1f -. x2114_l;
        x21AF_l = x21AF_l *. x2114_l;
        x21AF_l = x21AF_l *. float(p_dose_factor);
        x21AF_l = x21AF_l /. 100f;
        x21AF_l = x21AF_l *. float(cFF90_w);
        x21AF_l = x21AF_l /. 100f;
        x3E0C_l = x21AF_l;
        text_pos(0, 7);
        print("          ");
        x[0x1CE8 + x1D04 * 4]_l = pulses_total_l - x3E02_l;
        x1D04++;
        x1D04 = x1D04 & 3;
        x3E02_l = pulses_total_l;
        x3E10_l = 0;
        i = 0;
        while (1) {
          if (i >= 5) break;
          x3E10_l = x3E10_l +. float(x[0x1CE8 + i * 4]_l);
          i++;
        }
        x3E10_l = x3E10_l /. 5f;
        x21AF_l = x3E10_l *. p_gm_c3_l *. x3E10_l *. x3E10_l;
        x21AF_l = x21AF_l +. x3E10_l *. p_gm_c2_l *. x3E10_l;
        x21AF_l = x21AF_l +. x3E10_l *. p_gm_c1_l;
        x21AF_l = x21AF_l +. p_gm_c0_l;
        if ((x21AF_l < 0 /*float*/)) {
          x21AF_l = 0;
        }
        x21AF_l = x21AF_l *. (x[0x21BA + p_dose_unit * 4]_l *. float(p_dose_factor));
        x21AF_l = x21AF_l /. 100f;
        x21AF_l = x21AF_l /. 100f;
        x21AF_l = x21AF_l *. float(cFF92_w);
        x14C2_l = x21AF_l;
        if (x1F39 == 0) {
          if ((dead_time_w < 0x012C)) {
            x1F39 = 1;
            beep(0x57);
          }
        } else {
          if ((0x0190 < dead_time_w)) {
            x1F39 = 0;
            beep(0x57);
          }
        }
        text_pos(0x0C, 3);
        if (x1F39 != 0) {
          x21AF_l = x14C2_l;
          print("GM  ");
          if (x21AF_l /. x[0x21BA + p_dose_unit * 4]_l != 1e+08f) {
            if (x21AF_l /. x[0x21BA + p_dose_unit * 4]_l >= 1e+08f /*float*/) {
              24.5 = 1;
              text_pos(0, 6);
              print(" GM DETECTOR");
            }
          }
          if (x21AF_l != 0) goto L6956;
          24.5 = 1;
          x21AF_l = x3E0C_l;
          text_pos(0x0C, 3);
          print("noGM");
          text_pos(0, 6);
          print("NaI DETECTOR");
          goto L6956;
        }
        x21AF_l = x3E0C_l;
        print(" NaI");
L6956:
        t18 = BYTE1(x247B_l +. x21AF_l);
        x247B_l = x247B_l +. x21AF_l;
        x1F67++;
        if (x1F67 != p_dose_period) {
          R6 = t18;
        } else {
          x20F6_l = x20F6_l +. x247B_l;
          x247B_l = x247B_l /. float(p_dose_period);
          x1F90_l = x247B_l;
          x247B_l = 0;
          if (p_dose_average != 0) {
            x[0x20CE + y_scale * 4]_l = x1F90_l;
            y_scale++;
            if (y_scale == p_dose_samples) {
              y_scale = 0;
            }
            x13F1_l = 0;
            j = 0;
            while (1) {
              if (j >= p_dose_samples) break;
              x13F1_l = x13F1_l +. x[0x20CE + j * 4]_l;
              j++;
            }
            t19 = x210B + 1;
            x210B++;
            if ((p_dose_samples < t19)) {
              x210B = p_dose_samples;
            }
            x13F1_l = x13F1_l /. float(x210B);
            goto L6A76;
          }
          x13F1_l = x1F90_l;
L6A76:
          j = 0;
          x13E9_l = x13F1_l;
          while (1) {
            if ((x13E9_l < 0.3f /*float*/)) break;
            j++;
            x13E9_l = x13E9_l /. 10f;
          }
          if (x13E9_l != 0.2f) {
            if (x13E9_l >= 0.2f /*float*/) {
              if (x1CE7 - j == 1) {
                j = x1CE7;
              }
            }
          }
          x1CE7 = j;
          if (j != 0) {
            i = (j - 1) / 3;
            d62 = (j - 1) % 3;
            d62 = 0x32 - d62;
          } else {
            i = 0;
            d62 = 0x30;
          }
          x13E9_l = x13F1_l;
          j = 0;
          while (1) {
            if (j >= i) break;
            x13E9_l = x13E9_l /. 1000f;
            j++;
          }
          x1CE0 = d62;
          text_pos(0, 7);
          if (24.5) {
            print("  OVERLOAD");
            text_pos(0x0B, 0x0C);
            print("OVLD");
            memcpy(0x2402, 5);
          } else {
            print("                ");
            text_pos(0, 6);
            print("                ");
            sprintf(&text_buf, &x1CDD, x13E9, x13EA, x13EB, x13EC);
          }
          24.5 = 0;
          d65 = 0;
          while (1) {
            if (d65 >= 4 /*signed*/) break;
            gfx_pos(d65 * 2 + 1, 4);
            j = x[{rlc(d65, C) - rlc(d65, C) - CY((d65 & 0x80)),0x17} + (d65 + 0x2400)];
            d5A_w = 0x0154;
            if (j == 0x2E) {
              d5A_w = 0x0176;
            }
            if ((0x2F < j)) {
              if ((j < 0x3A)) {
                d5A_w = j - 48;
                d5A_w = {HI(j - 48),d5B} * 0x0022;
              }
            }
            gfx_bitmap(DPH1DPL1, c:(0xB07C + d5A_w));
            d65++;
          }
          text_pos(0x0B, 5);
          if (p_dose_unit != 1) {
            if (p_dose_unit == 2) goto L6C68;
            if (p_dose_unit == 0) {
              print(c:(LO(i * 6) + 0xD300 + {HI(i * 6),0xB6}));
            }
          } else {
            print(c:(LO(i * 6) + 0xD300 + {HI(i * 6),0xE6}));
            goto L6C7B;
L6C68:
            print(c:(LO(i * 6) + 0xD300 + {HI(i * 6),0xCE}));
          }
L6C7B:
          if (p_dose_output != 1) {
            if (p_dose_output != 2) {
              goto L6E41;
            }
            if (!20.4) {
              goto L6E41;
            }
            if ((x2413_w < 0xFFFB)) {
              x21AC_p = &x1F90;
              x2413_w = x2413_w;
              bank0_write(*[x21AC_p], ?(), ?());
              x2413_w = x2413_w;
              bank0_write(*[x21AC_p + 1], ?(), ?());
              x2413_w = x2413_w;
              bank0_write(*[x21AC_p + 2], ?(), ?());
              x2413_w = x2413_w;
              bank0_write(*[x21AC_p + 3], ?(), ?());
              x[{LO(rec_count * 3) + HI(x21B4 * 3 + 0x2583),x21B4 * 3 + 0x83}]_p = rec_end_p;
              t20 = carry(x3DE4, 4);
              x3DE4 += 4;
              dose_bytes += CY(t20);
              goto L6E41;
            }
            20.4 = 0;
            text_pos(6, 2);
            print("MF");
            gfx_pos(0, 0);
            gfx_bitmap(DPH1DPL1, c:cB9FE);
            gfx_show();
            beep(0x42);
            goto L6E41;
          }
          x21AC_p = &x1F90;
          t21 = checksum ^ x1F90;
          checksum = checksum ^ x1F90;
          checksum = x1F91 ^ t21;
          checksum = x1F92 ^ (x1F91 ^ t21);
          checksum = x1F93 ^ (x1F92 ^ (x1F91 ^ t21));
          out_buf_l = x1F90_l;
          com_send(4, &out_buf);
          com_wait_tx();
L6E41:
          x13E9_l = x20F6_l /. 3600f;
          x13ED_l = x13E9_l;
          j = 0;
          while (1) {
            if ((x13E9_l < 0.3f /*float*/)) break;
            j++;
            x13E9_l = x13E9_l /. 10f;
          }
          if (j != 0) {
            i = (j - 1) / 3;
            d62 = (j - 1) % 3;
            d62 = 0x32 - d62;
          } else {
            i = 0;
            d62 = 0x32;
          }
          j = 0;
          while (1) {
            if (j >= i) break;
            x13ED_l = x13ED_l /. 1000f;
            j++;
          }
          x1CE0 = d62;
          t22 = sprintf(&text_buf, &x1CDD, x13ED, x13EE, x13EF, x13F0);
          d65 = 0;
          R6 = HI(t22);
          while (1) {
            if (d65 >= 4 /*signed*/) break;
            gfx_pos(d65 * 2 + 1, 0x0C);
            j = x[{rlc(d65, C) - rlc(d65, C) - CY((d65 & 0x80)),0x17} + (d65 + 0x2400)];
            d5A_w = 0x0154;
            R6 = rlc(d65, C) - rlc(d65, C) - CY((d65 & 0x80));
            if (j == 0x2E) {
              d5A_w = 0x0176;
            }
            if ((0x2F < j)) {
              if ((j < 0x3A)) {
                d5A_w = j - 48;
                d5A = HI({HI(j - 48),d5B} * 0x0022);
                t23 = HI({HI(j - 48),d5B} * 0x0022);
                d5B = d5B * 0x22;
                R6 = t23;
              }
            }
            gfx_bitmap(DPH1DPL1, c:(0xB07C + d5A_w));
            d65++;
          }
          gfx_show();
          text_pos(0x0B, 0x0D);
          if (p_dose_unit != 1) {
            if (p_dose_unit == 2) goto L6FCC;
            if (p_dose_unit == 0) {
              print(c:(LO(i * 4) + 0xD300 + {HI(i * 4),0xFE}));
            }
          } else {
            print(c:(LO(i * 4) + 0xD400 + {HI(i * 4),0x1E}));
            goto L6FDF;
L6FCC:
            print(c:(LO(i * 4) + 0xD400 + {HI(i * 4),0x0E}));
          }
L6FDF:
          x1F67 = 0;
        }
      }
L6FE4:
      A = p_dose_alarm;
      if (p_dose_alarm == 0) {
        A = xFE33;
      }
      if (A != 0) {
        if (p_dose_unit != 1) {
          if (p_dose_unit != 2) {
            if (p_dose_unit == 0) {
              d54 = LO(int(x1F90_l /. 10000f));
              d53 = BYTE1(int(x1F90_l /. 10000f));
              d52 = BYTE2(int(x1F90_l /. 10000f));
              d51 = BYTE3(int(x1F90_l /. 10000f));
            }
          }
        } else {
          d54 = LO(int(x1F90_l /. 100f));
          d53 = BYTE1(int(x1F90_l /. 100f));
          d52 = BYTE2(int(x1F90_l /. 100f));
          d51 = BYTE3(int(x1F90_l /. 100f));
        }
        R6 = p_dose_alarm;
        if (p_dose_alarm_w != d51_l) {
          if (p_dose_alarm_w >= d51_l) goto L7087;
        }
        text_pos(6, 7);
        print("ALARM");
        if (p_dose_output != 1) {
          if (!remote) {
            sound_on();
            RCAP2L = 0x00F5;
            TR2 = 1;
            26.0 = 1;
          }
        }
        timer55 = 0x0C;
      }
L7087:
      while (1) {
        if (second_flag) break;
        if (key_count != 0) {
          t24 = key_get();
          key = t24;
          if (key == 0xB2) {
            if (26.0) {
              sound_off();
            }
            26.0 = 0;
            ana_running = 0;
            break;
          }
          key = 0;
        }
        if (timer55 != 0) continue;
        timer55 = 0x78;
        A = p_dose_alarm;
        if (p_dose_alarm == 0) {
          A = xFE33;
        }
        if (A == 0) continue;
        text_pos(6, 7);
        print("     ");
        if (!26.0) continue;
        sound_off();
        26.0 = 0;
      }
      seconds_w = 0;
      second_flag = 0;
    }
    if (key != 0) break;
  }
  if (p_dose_output == 1) {
    out_buf = checksum;
    t25 = com_send(1, &out_buf);
    com_wait_tx();
    R6 = HI(t25);
  }
  com_off();
  text_pos(0x0C, 2);
  print("STOP");
  slave_cmd(0x53);
  key_flush();
  IE1 = 0;
  EX1 = 1;
  clock_on = 0;
  p_ana_time_w = x3DFC_w;
  p_dose_period = x1F8B;
  p_ana_livetime = x21F8;
  wait_key({R6,0xB2}, 2);
  goto_state(&next_state);
}

/* 071C5 */
void state_stabilization(R6)
{
  x3E39_w = 0;
  20.1 = 0;
  gfx_pos(0, 0);
  screen_title(c:cB978, R6);
  text_pos(0, 4);
  print("  PUT Cs SOURCE ");
  text_pos(0, 6);
  print("   TO THE HEAD  ");
  text_pos(0, 8);
  print("  OF THE GR-130 ");
  text_pos(0, 0x0D);
  print("LONG PRESS DOWN   TO CONTINUE    OR UP TO EXIT  ");
  sprintf(&msg_buf, "*X%c%c", 0x32, 0xB2);
  t1 = remote_send4(&msg_buf);
  20.3 = 0;
  R5 = BYTE2(t1);
  R6 = BYTE1(t1);
  while (1) {
    t2 = idle(R6, R5);
    key = 0;
    R5 = BYTE2(t2);
    R6 = BYTE1(t2);
    if (key_count != 0) {
      t3 = key_get();
      key = t3;
      if (key == 0x33) {
        t4 = goto_state(&next_state);
        R5 = BYTE2(t4);
        R6 = BYTE1(t4);
      } else {
        sprintf(&msg_buf, "*C%c%c", 0, key);
        t5 = remote_send4(&msg_buf);
        R5 = BYTE2(t5);
        R6 = BYTE1(t5);
      }
      if (key == 0x30) {
        20.3 = 1;
        break;
      }
    }
    if (key == 0xB2) break;
    if (key != 0x32) continue;
  }
  lcd_clear_text();
  range_set(p_range);
  slave_reset();
  x21F8 = p_ana_livetime;
  p_ana_livetime = 1;
  x2133 = gain;
  x1D00_l = gain_f_l;
  gain = 0x7F;
  gain_f_l = 127f;
  dac_write(0x1CD3, 0x7F);
  x3DFC_w = p_ana_time_w;
  p_ana_time_w = 8;
  d68 = 0xC8;
  x2581_w = 0x00C8 / 8;
  x2581_w = x1F97_w / (0x00C8 / 8);
  t6 = slave_hello();
  key = t6;
  slave_cmd(0x4C);
  t7 = slave_read(1);
  t8 = t7 + key;
  key = t7 + key;
  if (t8 != 0) {
    beep(0x54);
    text_pos(4, 0x0A);
    print("ERROR #1");
    text_pos(0, 0x0E);
    print("LONG PRESS DOWN   TO CONTINUE   ");
    sprintf(&msg_buf, "*!%c%c", 0, 1);
    t9 = remote_send4(&msg_buf);
    wait_key({BYTE1(t9),0xB2}, BYTE2(t9));
    slave_cmd(0x53);
    stab_restore();
    x1F46 = 1;
    goto_state(&next_state);
  }
  text_pos(0, 4);
  print("  STABILIZATION ");
  text_pos(0, 6);
  print("   IN PROGRESS  ");
  key = 0;
  key_flush();
  23.0 = 1;
  second_flag = 0;
  seconds_w = 0;
  slave_first_done = 0;
  23.4 = 0;
  ana_running = 1;
  while (1) {
    if (!23.4) continue;
    while (1) {
      if (!ana_running) {
        break;
      }
      if (slave_err != 0) {
        ana_running = 0;
        slave_cmd(0x53);
        key_flush();
        IE1 = 0;
        EX1 = 1;
        TMOD = TMOD & 0xF7;
        beep(0x54);
        text_pos(4, 0x0A);
        print("ERROR #1");
        text_pos(0, 0x0E);
        print("LONG PRESS DOWN   TO CONTINUE   ");
        sprintf(&msg_buf, "*!%c%c", 0, 1);
        t10 = remote_send4(&msg_buf);
        wait_key({BYTE1(t10),0xB2}, BYTE2(t10));
        stab_restore();
        x1F46 = 1;
        goto_state(&next_state);
      }
      if (23.0) {
        23.0 = 0;
        d48_w = 0;
        spectrum_clear();
      } else {
        d5A_w = 0x0014;
        while (1) {
          if (d5A_w >= 0x00FF /*signed*/) break;
          x[d5A_w * 2 + 5]_w = x[d5A_w * 2 + 5]_w + {x[0x2212 + d5A_w * 2],x[0x2211 + d5A_w * 2]};
          if ((d48_w < x[d5A_w * 2 + 5]_w)) {
            d48_w = x[d5A_w * 2 + 5]_w;
            d2B_w = d5A_w;
          }
          d5B++;
          if (d5B == 0) {
            d5A++;
          }
        }
      }
      t11 = x3E3A + 1;
      x3E3A++;
      if (t11 == 0) {
        x3E39++;
      }
      text_pos(2, 8);
      sprintf(&text_buf, "TIMEOUT%4u s", x3E39_w);
      print(&text_buf);
      while (1) {
        if (second_flag) goto L757D;
        if (key_count != 0) {
          t12 = key_get();
          key = t12;
          sprintf(&msg_buf, "*C%c%c", 0, key);
          remote_send4(&msg_buf);
          key_flush();
          ana_running = 0;
          slave_first_done = 0;
          goto L757D;
        }
        if ((x2581_w < d48_w)) break;
        if (d68 != 0) continue;
      }
      text_pos(2, 8);
      print("COMPUTING ...");
      ana_running = 0;
      slave_first_done = 0;
L757D:
      second_flag = 0;
    }
    key_flush();
    IE1 = 0;
    EX1 = 1;
    if (d42 == xFE02) {
      if (seconds == p_ana_time) {
        if ((d48_w < x2581_w)) goto L75B4;
      }
    }
    if (key == 0) {
      if (d68 != 0) goto L7622;
    }
L75B4:
    lcd_clear_text();
    text_pos(0, 5);
    print(c:cACE4);
    text_pos(0, 0x0E);
    print("LONG PRESS DOWN   TO CONTINUE   ");
    sprintf(&msg_buf, "*!%c%c", 0, 5);
    t13 = remote_send4(&msg_buf);
    beep(0x54);
    wait_key({BYTE1(t13),0xB2}, BYTE2(t13));
    slave_cmd(0x53);
    stab_restore();
    x1F46 = 1;
    goto_state(&next_state);
    goto L77F4;
L7622:
    far_call(1);
    if (20.3) {
      com_on();
      sprintf(&text_buf, "%4bu", gain);
      com_send(4, &text_buf);
      com_wait_tx();
      com_off();
    }
    x3DF3_l = gain_f_l;
    x3DEF_l = this_ch_l;
    t14 = gain_adjust();
    if (t14 != 0) {
      lcd_clear_text();
      lcd_clear_text();
      text_pos(0, 4);
      print(c:cAEDF);
      sprintf(&msg_buf, "*!%c%c", 0, 4);
      beep(0x54);
      remote_send4(&msg_buf);
      break;
    }
    if (20.3) {
      sprintf(&out_buf, "%6u", x[d2B_w * 2 + 3]_w);
      sprintf(&x1D0B, "%6u", x[d2B_w * 2 + 5]_w);
      sprintf(&x1D11, "%6u", x[d2B_w * 2 + 7]_w);
      sprintf(&x1D17, "%7.2f", this_ch_l);
      sprintf(&x1D1E, "%6.2f", this_fwhm_l);
      sprintf(&x1D24, "%4bu", gain);
      memcpy(0x1D02, 5);
      com_on();
      com_send(0x0025, &out_buf);
      com_wait_tx();
      com_off();
    }
L77F4:
    if (!20.3) {
      x1CE3_l = 0.5f;
      if (p_range == 0) {
        x1CE3_l = 1f;
      }
      t15 = x1CE3_l;
      t16 = fabs(x3DEF_l -. x1471_l);
      if ((t16 < t15 /*float*/)) {
        t17 = abs_int({BYTE1(int(this_fwhm_l -. stab_fwhm_l)),LO(int(this_fwhm_l -. stab_fwhm_l))});
        x13E1_l = float(t17);
        if ((x13E1_l < 0.3f /*float*/)) {
          20.1 = 1;
          break;
        }
        d68 = 0xC8;
        t18 = fwhm_average(this_fwhm_l);
        stab_fwhm_l = t18;
        goto L7893;
      }
      d68 = 0xC8;
      goto L7893;
    }
    d68 = 0xC8;
L7893:
    p_ana_time_w = 0x00C8;
    x2581_w = 0x00C8 / p_ana_time_w;
    x2581_w = x1F97_w / (0x00C8 / p_ana_time_w);
    23.4 = 0;
    23.0 = 1;
    ana_running = 1;
    if (key != 0) break;
  }
  if (20.1) {
    lcd_clear_text();
    text_pos(0, 3);
    print("  STABILIZATION ");
    text_pos(0, 5);
    print("                ");
    text_pos(7, 5);
    print("OK");
    stab_peak_l = this_ch_l;
    t19 = fwhm_average(this_fwhm_l);
    stab_fwhm_l = t19;
    x[&res_const + p_range * 4]_l = 25.729f *. stab_fwhm_l;
    text_pos(1, 7);
    sprintf(&text_buf, "PEAK %4.1f ch", 0.05f +. this_ch_l);
    print(&text_buf);
    text_pos(1, 9);
    sprintf(&text_buf, "FWHM %5.1f", stab_fwhm_l);
    x3F1F_p = " %";
    strcat(&text_buf);
    print(&text_buf);
    text_pos(1, 0x0B);
    sprintf(&text_buf, "GAIN %3bu", gain);
    print(&text_buf);
    text_pos(0, 0x0D);
    print("REMOVE Cs SOURCE");
    beep(0x57);
    x2133 = gain;
    x1D00_l = gain_f_l;
    t20 = clock_seconds();
    stab_time_l = t20;
    goto L7A46;
  }
  x1F46 = 1;
L7A46:
  slave_cmd(0x53);
  text_pos(0, 0x0E);
  print("LONG PRESS DOWN   TO CONTINUE   ");
  t21 = stab_restore();
  key_flush();
  wait_key({BYTE1(t21),0xB2}, BYTE2(t21));
  goto_state(&next_state);
}

/* 07A70 */
void state_remote(R6)
{
  screen_title(c:cBDA8, R6);
  if (!remote) {
    text_pos(0, 4);
    print("  WAITING FOR   ");
    text_pos(0, 6);
    print("  PC RESPONSE   ");
    text_pos(0, 9);
    print("                   TO CANCEL                     PUSH BUTTON UP ");
  } else {
    text_pos(0, 8);
    print(" REMOTE CONTROL  ALREADY ACTIVE ");
  }
  key_flush();
  if (!remote) {
    com_off();
    com_on();
    timer1s = 0x19;
    while (1) {
      if (timer1s == 0) break;
      if (rx_count != 0) {
        t1 = com_get();
        if (t1 == 0x55) {
          com_send({t1 ^ 0x55,1}, "*");
          com_wait_tx();
          remote = 1;
          20.5 = 1;
          break;
        }
      }
      if (key_count == 0) continue;
      t2 = key_get();
      key = t2;
      if (key != 0x33) continue;
    }
    lcd_clear_text();
    if (!remote) {
      text_pos(0, 8);
      print("   REMOTE OFF   ");
      com_off();
      beep(0x54);
    } else {
      text_pos(0, 8);
      print(" REMOTE CONTROL  ALREADY ACTIVE ");
    }
  }
  key_flush();
  timer55 = 0x1E;
  wait_timer55(A);
  state_msg = x1F4E;
  goto_state(&next_state);
}

/* 07B51  called from 7D30 815C */
R5R6 memory_page()
{
  d5E_w = x[{LO(rec_count * 3) + HI(x21B4 * 3 + 0x2583),x21B4 * 3 + 0x83} + 1]_w;
  text_pos(3, 3);
  print("STORED");
  if (d5E_w == 0) {
    text_pos(d5F | d5E, 5);
    print("MEMORY IS EMPTY");
  } else {
    text_pos(0, 5);
    print("SAMPLES");
    text_pos(8, 5);
    x3E4D_p = "%5u";
    A = x3D1D + x3DE4;
    R0 = 2;
    R6 = HI(survey_bytes_w + dose_bytes_w);
    while (1) {
      t1 = R0 - 1 != 0;
      A = LO(R6A >> 1);
      R0 = R0 - 1;
      R6 = R6 >> 1;
      if (t1) continue;
    }
    sprintf(&text_buf, R6, A);
    print(&text_buf);
    text_pos(0, 6);
    print("SPECTRA");
    text_pos(9, 6);
    sprintf(&text_buf, "%4u", spec_count_w);
    print(&text_buf);
  }
  text_pos(0, 8);
  print("SPACE AVAILABLE");
  text_pos(0, 0x0A);
  print("SAMPLES");
  text_pos(8, 0x0A);
  if ((0xFFF5 < d5E_w)) {
    memcpy(0x2402, 5);
  } else {
    x3E4D_p = "%5u or";
    A = 0xFF - d5F;
    R0 = 2;
    R6 = HI(0xFFFF - d5E_w);
    while (1) {
      t2 = R0 - 1 != 0;
      A = LO(R6A >> 1);
      R0 = R0 - 1;
      R6 = R6 >> 1;
      if (t2) continue;
    }
    sprintf(&text_buf, R6A - 21);
  }
  print(&text_buf);
  text_pos(0, 0x0B);
  print("SPECTRA");
  text_pos(9, 0x0B);
  t3 = sprintf(&text_buf, "%4u", (0xFFFF - d5E_w) / 0x0217);
  print(&text_buf);
  text_pos(0, 0x0E);
  print("LONG PRESS DOWN   TO CONTINUE   ");
  return {R4,0x0E,HI(t3),0};
}

/* 07D27 */
void state_status(R6)
{
  screen_title(c:cBA84, R6);
  t1 = memory_page();
  key = 0;
  wait_key({BYTE1(t1),0xB2}, BYTE2(t1));
  goto_state(&next_state);
}

/* 07D45 */
void state_dump(R6)
{
  screen_title(c:cBA84, R6);
  text_pos(1, 4);
  print("TO DUMP MEMORY");
  text_pos(0, 6);
  print("PUSH BUTTON DOWN");
  text_pos(4, 0x0A);
  print("TO CANCEL");
  text_pos(1, 0x0C);
  print("PUSH BUTTON UP");
  sprintf(&msg_buf, "*X%c%c", 0x32, 0x33);
  t1 = remote_send4(&msg_buf);
  key_flush();
  R5 = BYTE2(t1);
  R6 = BYTE1(t1);
  while (1) {
    t2 = idle(R6, R5);
    R5 = BYTE2(t2);
    R6 = BYTE1(t2);
    if (key_count == 0) continue;
    t3 = key_get();
    key = t3;
    sprintf(&msg_buf, "*C%c%c", 0, key);
    t4 = remote_send4(&msg_buf);
    if (key != 0x32) {
      if (key != 0xB2) {
        R5 = BYTE2(t4);
        R6 = BYTE1(t4);
        if (key != 0x33) continue;
        goto_state(&next_state);
      }
    }
    lcd_clear_text();
    text_pos(1, 6);
    print("TRANSFERRING...");
    key_flush();
    A = rec_count;
    if (rec_count == 0) {
      A = x21B4;
    }
    if (A != 0) {
      com_on();
      x1F68_p = 0x000000;
      d5A_w = 1;
      while (1) {
        if ((rec_count_w < d5A_w)) {
          break;
        }
        checksum = 0;
        memcpy(0x1D02, 5);
        x21A9_w = x[{LO(d5A * 3) + HI(d5B * 3 + 0x2583),d5B * 3 + 0x83} + 1]_w - x[{LO(d5A * 3) + HI(d5B * 3 + 0x2580),d5B * 3 + 0x80} + 1]_w;
        t5 = carry(x21AA, 0x1B);
        x21AA += 0x1B;
        x21A9 += CY(t5);
        x21AC_p = &x21A9;
        x1D09 = x21AA;
        t6 = checksum ^ x21AA;
        checksum = checksum ^ x21AA;
        x1D0A = x21A9;
        checksum = x21A9 ^ t6;
        x1F69_w = x1F69_w;
        t7 = bank0_read(?(), ?());
        key = t7;
        if (t7 != 0x44) {
          if (t7 != 0x53) {
            if (t7 != 0x41) {
              goto L8025;
            }
            header_from_store(key);
            d5C_w = 0x002F;
            while (1) {
              if (d5C_w >= 0x022F /*signed*/) break;
              x1F69_w = x1F69_w;
              t8 = bank0_read(?(), ?());
              x[&out_buf + d5C_w] = t8;
              checksum = checksum ^ x[&out_buf + d5C_w];
              d5D++;
              if (d5D == 0) {
                d5C++;
              }
            }
            x1F34 = checksum;
            com_send(0x0230, &out_buf);
            com_wait_tx();
            goto L8025;
          }
        }
        header_from_store(key);
        com_send(0x002F, &out_buf);
        com_wait_tx();
        while (1) {
          if (x1F69_w >= x[{LO(d5A * 3) + HI(d5B * 3 + 0x2583),d5B * 3 + 0x83} + 1]_w) break;
          x1F69_w = x1F69_w;
          t9 = bank0_read(?(), ?());
          out_buf = t9;
          checksum = checksum ^ out_buf;
          com_send(1, &out_buf);
          com_wait_tx();
        }
        out_buf = checksum;
        com_send(1, &out_buf);
        com_wait_tx();
L8025:
        d5B++;
        if (d5B == 0) {
          d5A++;
        }
      }
      com_off();
    }
    t10 = goto_state(&next_state);
    R5 = BYTE2(t10);
    R6 = BYTE1(t10);
  }
}

/* 08040 */
void state_erase(R6)
{
  screen_title(c:cBA84, R6);
  text_pos(0, 4);
  print("TO ERASE MEMORY ");
  text_pos(0, 6);
  print(c:cADEC);
  sprintf(&msg_buf, "*X%c%c", 0x32, 0x33);
  t1 = remote_send4(&msg_buf);
  key_flush();
  i = 0;
  R5 = BYTE2(t1);
  R6 = BYTE1(t1);
  while (1) {
    t2 = idle(R6, R5);
    key = 0;
    R5 = BYTE2(t2);
    R6 = BYTE1(t2);
    if (key_count != 0) {
      t3 = key_get();
      key = t3;
      sprintf(&msg_buf, "*C%c%c", 0, key);
      t4 = remote_send4(&msg_buf);
      R5 = BYTE2(t4);
      R6 = BYTE1(t4);
      if (key == 0x33) {
        t5 = goto_state(&next_state);
        R5 = BYTE2(t5);
        R6 = BYTE1(t5);
      }
    }
    if (key != 0x32) continue;
    if ((i < 2)) {
      text_pos(LO(i * 6) + 2, 0x0E);
      print("CLEAR");
      R5 = 0x0E;
    }
    i++;
    if (i != 3) continue;
  }
  rec_end = i ^ 3;
  x2413 = i ^ 3;
  x2414 = i ^ 3;
  x1F68_p = 0x000000;
  rec_count_w = 0;
  x[&rec_table + 3 * 0]_p = rec_end_p;
  spec_count_w = 0;
  survey_bytes_w = 0;
  dose_bytes_w = 0;
  lcd_clear_text();
  t6 = memory_page();
  key = 0;
  wait_key({BYTE1(t6),0xB2}, BYTE2(t6));
  goto_state(&next_state);
}

/* 08171 */
void state_cal_clock(R6)
{
  screen_title(c:cBC9C, R6);
  text_pos(4, 4);
  print("DD-MM-YY");
  text_pos(4, 0x0A);
  print("HH:MM:SS");
  rtc_control = 0x40;
  x2203 = rtc_sec - 1;
  rtc_control = 0;
  i = 5;
  d62 = LO(i * 9);
  d65 = c[{LO(i * 9) * 2 - LO(i * 9) * 2 - CY((LO(i * 9) & 0x80)),2} + (LO(i * 9) + 0xD300)] - 1;
  d67 = c[{LO(i * 9) * 2 - LO(i * 9) * 2 - CY((LO(i * 9) & 0x80)),3} + (LO(i * 9) + 0xD300)];
  t1 = {LO(i * 9) * 2 - LO(i * 9) * 2 - CY((LO(i * 9) & 0x80)),3} + (LO(i * 9) + 0xD300);
  gfx_pos(d65, c[{LO(i * 9) * 2 - LO(i * 9) * 2 - CY((LO(i * 9) & 0x80)),3} + (LO(i * 9) + 0xD300)]);
  gfx_row(t1, DPH1DPL1, 3);
  j = 1;
  while (1) {
    if ((c[{rlc(d62, C) - rlc(d62, C) - CY((d62 & 0x80)),4} + (d62 + 0xD300)] < j)) break;
    gfx_row({rlc(d62, C) - rlc(d62, C) - CY((d62 & 0x80)),4} + (d62 + 0xD300), DPH1DPL1, 0xFF);
    j++;
  }
  gfx_show();
  while (1) {
    key = 0;
    if (key_count != 0) {
      t2 = key_get();
      key = t2;
      if (t2 != 0x11) {
        if (t2 == 0x12) goto L827C;
        if (t2 == 0x13) goto L827C;
        if (t2 == 0x30) {
          goto L82C5;
        }
        if (t2 == 0x31) {
          goto L82D7;
        }
        if (t2 == 0x32) {
          goto L82E9;
        }
        if (t2 == 0x33) {
          goto L839C;
        }
        if (t2 != 0x10) {
        }
      } else {
        gfx_pos(d65, d67);
        j = 0;
        while (1) {
          if ((c[{rlc(d62, C) - rlc(d62, C) - CY((d62 & 0x80)),4} + (d62 + 0xD300)] < j)) break;
          gfx_row({rlc(d62, C) - rlc(d62, C) - CY((d62 & 0x80)),4} + (d62 + 0xD300), DPH1DPL1, 0);
          j++;
        }
        gfx_show();
        goto L843F;
L827C:
        text_pos(d65 + 1, d67);
        print("  ");
        if (i == 5) {
          if (key == 0x13) {
            rtc_control = 0xC0;
            if ((0x30 < rtc_sec)) {
              rtc_sec = 0x59;
              x2203 = 0x59;
            } else {
              rtc_sec = 0;
            }
            rtc_control = 0;
            goto L843F;
L82C5:
            if ((0 < i)) {
              i--;
            } else {
              i = 5;
              goto L843F;
L82D7:
              if ((i < 5)) {
                i++;
              } else {
                i = 0;
                goto L843F;
L82E9:
                if (i != 5) {
                  rtc_control = 0xC0;
                  t3 = table_ptr(0, c:(0xD305 + {rlc(d62, carry(t2 - 19, 0xE3)) - rlc(d62, carry(t2 - 19, 0xE3)) - CY((d62 & 0x80)),d62}));
                  x2130 = BYTE2(t3);
                  x2131 = BYTE1(t3);
                  x2132 = LO(t3);
                  *(t3) = *[t3] - c[{rlc(d62, C) - rlc(d62, C) - CY((d62 & 0x80)),0x0A} + (d62 + 0xD300)];
                  d4E = *[t3] & 0x0F;
                  C = 9 >= (*[t3] & 0x0F);
                  R7 = *[t3];
                  if ((9 < (*[t3] & 0x0F))) {
                    sub_DF97(x2130_p, 0xFA);
                  }
                  R6 = c[{rlc(d62, C) - rlc(d62, C) - CY((d62 & 0x80)),8} + (d62 + 0xD300)];
                  if (c[{rlc(d62, C) - rlc(d62, C) - CY((d62 & 0x80)),8} + (d62 + 0xD300)] >= R7) {
                    if (R7 >= c[{rlc(d62, C) - rlc(d62, C) - CY((d62 & 0x80)),9} + (d62 + 0xD300)]) goto L838E;
                  }
                  *(x2130_p) = R6;
L838E:
                  rtc_control = 0;
                }
                x2203 = 0x59;
                goto L843F;
L839C:
                if (i != 5) {
                  rtc_control = 0xC0;
                  t4 = table_ptr(0, c:(0xD305 + {rlc(d62, carry(t2 - 19, 0xE3)) - rlc(d62, carry(t2 - 19, 0xE3)) - CY((d62 & 0x80)),d62}));
                  x2130 = BYTE2(t4);
                  x2131 = BYTE1(t4);
                  x2132 = LO(t4);
                  sub_DF97(t4, c[{rlc(d62, C) - rlc(d62, C) - CY((d62 & 0x80)),0x0A} + (d62 + 0xD300)]);
                  d4E = *[t4] & 0x0F;
                  C = 9 >= (*[t4] & 0x0F);
                  R7 = *[t4];
                  if ((9 < (*[t4] & 0x0F))) {
                    sub_DF97(x2130_p, 6);
                  }
                  if ((c[{rlc(d62, C) - rlc(d62, C) - CY((d62 & 0x80)),8} + (d62 + 0xD300)] < R7)) {
                    *(x2130_p) = c[{rlc(d62, C) - rlc(d62, C) - CY((d62 & 0x80)),9} + (d62 + 0xD300)];
                  }
                  rtc_control = 0;
                }
                x2203 = 0x59;
              }
            }
          }
        }
      }
L843F:
      if (key != 0x30) {
        if (key != 0x31) goto L84A9;
      }
      d62 = LO(i * 9);
      d65 = c[{LO(i * 9) * 2 - LO(i * 9) * 2 - CY((LO(i * 9) & 0x80)),2} + (LO(i * 9) + 0xD300)] - 1;
      d67 = c[{LO(i * 9) * 2 - LO(i * 9) * 2 - CY((LO(i * 9) & 0x80)),3} + (LO(i * 9) + 0xD300)];
      t5 = {LO(i * 9) * 2 - LO(i * 9) * 2 - CY((LO(i * 9) & 0x80)),3} + (LO(i * 9) + 0xD300);
      gfx_pos(d65, c[{LO(i * 9) * 2 - LO(i * 9) * 2 - CY((LO(i * 9) & 0x80)),3} + (LO(i * 9) + 0xD300)]);
      gfx_row(t5, DPH1DPL1, 3);
      j = 1;
      while (1) {
        if ((c[{rlc(d62, C) - rlc(d62, C) - CY((d62 & 0x80)),4} + (d62 + 0xD300)] < j)) break;
        gfx_row({rlc(d62, C) - rlc(d62, C) - CY((d62 & 0x80)),4} + (d62 + 0xD300), DPH1DPL1, 0xFF);
        j++;
      }
      gfx_show();
L84A9:
      sprintf(&msg_buf, "*C%c%c", 0, key);
      remote_send4(&msg_buf);
    }
    rtc_control = 0x40;
    if (x2203 != rtc_sec) {
      text_pos(4, 6);
      sprintf(&text_buf, "%02bx-%02bx-%02bx", rtc_date, rtc_month, rtc_year);
      print(&text_buf);
      text_pos(4, 0x0C);
      sprintf(&text_buf, "%02bx:%02bx:%02bx", rtc_hour, rtc_min, rtc_sec);
      print(&text_buf);
      x2203 = rtc_sec;
    }
    rtc_control = 0;
    if (key == 0xB2) break;
  }
  state_msg = x1F4E;
  goto_state(&next_state);
}

/* 0858B  clear the screen, draw a title bitmap and the battery  called from 1E09 2696 2D65 33C2 35E8 385F 3A89 3BE2 and 12 more */
R6 screen_title(R3R2R1, R6)
{
  x3E3B = R3;
  x3E3C = R2;
  x3E3D = R1;
  gfx_clear();
  lcd_clear_text();
  gfx_show();
  gfx_pos(0, 0);
  gfx_bitmap(DPH1DPL1, x3E3C, x3E3D);
  gfx_pos(0x0C, 0);
  t1 = gfx_bitmap(DPH1DPL1, c:cC1D8);
  t2 = battery_draw({R6,0x0C}, BYTE2(t1));
  gfx_show();
}

/* 085CA  wait for button code R7  called from 1AA4 1F6A 2008 20B9 3158 35D5 3622 367F and 17 more */
R5R6 wait_key(R6R7, R5, R0)
{
  x3E3E = R7;
  if (remote) {
    sprintf(&msg_buf, "*X%c%c", 0, x3E3E);
    t1 = remote_send4(&msg_buf);
    R5 = BYTE2(t1);
    R6 = BYTE1(t1);
  }
  while (1) {
    key = 0;
    t2 = idle(R6, R5);
    R5 = BYTE2(t2);
    R6 = BYTE1(t2);
    if (key_count != 0) {
      t3 = key_get();
      key = t3;
      if (remote) {
        sprintf(&msg_buf, "*C%c%c", 0, key);
        t4 = remote_send4(&msg_buf);
        R5 = BYTE2(t4);
        R6 = BYTE1(t4);
      }
    }
    if (x3E3E != key) continue;
  }
  latch1_bit4(1);
  return R4R5R6R7;
}

/* 08644  'U', answer 2Ah  called from 02FD 1EF3 5221 606E 732A */
R7 slave_hello()
{
  slave_cmd(0x55);
  TR0 = 0;
  t1 = slave_read(1);
  TR0 = 1;
  R5 = t1;
  if (t1 == 0) {
    if (slave_buf == 0x2A) {
      return 0;
    }
  }
  return R5;
}

/* 08668  2Fh byte output header from a stored record  called from 7F0D 7F84 */
void header_from_store(R7)
{
  x1D0B = R7;
  checksum = checksum ^ R7;
  d62 = 7;
  while (1) {
    if (d62 >= 0x1B /*signed*/) break;
    x1F69_w = x1F69_w;
    t1 = (d62 < 0x1B /*signed*/);
    t2 = bank0_read(?(), ?());
    x[{rlc(d62, t1) - rlc(d62, t1) - CY((d62 & 0x80)),5} + (d62 + 0x1D00)] = t2;
    checksum = checksum ^ x[{rlc(d62, t1) - rlc(d62, t1) - CY((d62 & 0x80)),5} + (d62 + 0x1D00)];
    d62++;
  }
  x2130_p = &x1F8C;
  t3 = checksum ^ x1F8D;
  checksum = checksum ^ x1F8D;
  x1D20 = x1F8D;
  checksum = x1F8C ^ t3;
  x1D21 = x1F8C;
  x2130_p = &x1F95;
  checksum = x1F96 ^ (x1F8C ^ t3);
  x1D22 = x1F96;
  checksum = x1F95 ^ (x1F96 ^ (x1F8C ^ t3));
  x1D23 = x1F95;
  x1D24 = 0;
  checksum = x1F95 ^ (x1F96 ^ (x1F8C ^ t3));
  x21AC_p = &p_e0;
  d62 = 0x20;
  while (1) {
    if (d62 >= 0x2C /*signed*/) break;
    checksum = checksum ^ *[x21AC_p + {rlc(d62, d62 < 0x2C /*signed*/) - rlc(d62, d62 < 0x2C /*signed*/) - CY((d62 & 0x80)),d62} - 32];
    x[{rlc(d62, carry({rlc(d62, d62 < 0x2C /*signed*/) - rlc(d62, d62 < 0x2C /*signed*/) - CY((d62 & 0x80)),d62}, 0xFFE0)) - rlc(d62, carry({rlc(d62, d62 < 0x2C /*signed*/) - rlc(d62, d62 < 0x2C /*signed*/) - CY((d62 & 0x80)),d62}, 0xFFE0)) - CY((d62 & 0x80)),5} + (d62 + 0x1D00)] = *[x21AC_p + {rlc(d62, d62 < 0x2C /*signed*/) - rlc(d62, d62 < 0x2C /*signed*/) - CY((d62 & 0x80)),d62} - 32];
    d62++;
  }
  d62 = 0x2C;
  while (1) {
    if (d62 >= 0x2F /*signed*/) break;
    checksum = checksum;
    x[{rlc(d62, d62 < 0x2F /*signed*/) - rlc(d62, d62 < 0x2F /*signed*/) - CY((d62 & 0x80)),5} + (d62 + 0x1D00)] = 0;
    d62++;
  }
}

/* 087B8  2Fh byte output header from the settings  called from 375A 5368 6253 */
void header_build(R4R5, R7)
{
  x3E3F = R7;
  x3E40 = R4;
  x3E41 = R5;
  checksum = 0;
  memcpy(0x1D02, 5);
  x2130_p = &x3E40;
  t1 = checksum ^ x3E40;
  checksum = checksum ^ x3E40;
  checksum = x3E41 ^ t1;
  x1D09 = x3E41;
  x1D0A = x3E40;
  checksum = x3E3F ^ (x3E41 ^ t1);
  x1D0B = x3E3F;
  i = 7;
  d62 = 5;
  while (1) {
    if ((d62 < 0 /*signed*/)) break;
    checksum = checksum ^ x[{rlc(d62, d62 < 0 /*signed*/) - rlc(d62, d62 < 0 /*signed*/) - CY((d62 & 0x80)),0x0C} + (d62 + 0x2100)];
    x[&out_buf + i] = x[{rlc(d62, d62 < 0 /*signed*/) - rlc(d62, d62 < 0 /*signed*/) - CY((d62 & 0x80)),0x0C} + (d62 + 0x2100)];
    i++;
    d62--;
  }
  checksum = checksum ^ battery >> 1;
  x1D12 = battery >> 1;
  if (x3E3F != 0x44) {
    if (x3E3F != 0x53) {
      if (x3E3F == 0x41) {
        x21A9_w = x1F40_w;
      }
    } else {
      x21A9_w = p_survey_period;
    }
  } else {
    x21A9_w = p_dose_period;
  }
  x2130_p = &x21A9;
  t2 = checksum ^ x21A9;
  checksum = checksum ^ x21A9;
  checksum = x21AA ^ t2;
  x1D13 = x21AA;
  x1D14 = x21A9;
  checksum = p_range ^ (x21AA ^ t2);
  x1D15 = p_range;
  checksum = gain ^ (p_range ^ (x21AA ^ t2));
  x1D16 = gain;
  x21A9 = BYTE1(int(10f *. stab_peak_l));
  x21AA = LO(int(10f *. stab_peak_l));
  x2130_p = &x21A9;
  t3 = checksum ^ x21A9;
  checksum = checksum ^ x21A9;
  checksum = x21AA ^ t3;
  x1D17 = x21AA;
  x1D18 = x21A9;
  x21A9 = BYTE1(int(10f *. stab_fwhm_l));
  x21AA = LO(int(10f *. stab_fwhm_l));
  x2130_p = &x21A9;
  t4 = checksum ^ x21A9;
  checksum = checksum ^ x21A9;
  checksum = x21AA ^ t4;
  x1D19 = x21AA;
  x1D1A = x21A9;
  if (p_dose_unit != 1) {
    if (p_dose_unit == 2) goto L89C6;
    if (p_dose_unit != 0) goto L89CE;
    x3E3F = 0x52;
  } else {
    x3E3F = 0x47;
    goto L89D4;
L89C6:
    x3E3F = 0x53;
    goto L89D4;
L89CE:
    x3E3F = 0x49;
  }
L89D4:
  t5 = checksum ^ x3E3F;
  checksum = checksum ^ x3E3F;
  x1D1B = x3E3F;
  x2130_p = &x1F99;
  checksum = x1F9C ^ t5;
  checksum = x1F9B ^ (x1F9C ^ t5);
  checksum = x1F9A ^ (x1F9B ^ (x1F9C ^ t5));
  checksum = x1F99 ^ (x1F9A ^ (x1F9B ^ (x1F9C ^ t5)));
  x1D1C = x1F9C;
  x1D1D = x1F9B;
  x1D1E = x1F9A;
  x1D1F = x1F99;
  x2130_p = &x1F8C;
  checksum = x1F8C ^ (x1F99 ^ (x1F9A ^ (x1F9B ^ (x1F9C ^ t5))));
  checksum = x1F8D ^ (x1F8C ^ (x1F99 ^ (x1F9A ^ (x1F9B ^ (x1F9C ^ t5)))));
  x1D20 = x1F8D;
  x1D21 = x1F8C;
  x2130_p = &x1F95;
  checksum = x1F95 ^ (x1F8D ^ (x1F8C ^ (x1F99 ^ (x1F9A ^ (x1F9B ^ (x1F9C ^ t5))))));
  checksum = x1F96 ^ (x1F95 ^ (x1F8D ^ (x1F8C ^ (x1F99 ^ (x1F9A ^ (x1F9B ^ (x1F9C ^ t5)))))));
  x1D22 = x1F96;
  x1D23 = x1F95;
  x1D24 = 0;
  checksum = x1F96 ^ (x1F95 ^ (x1F8D ^ (x1F8C ^ (x1F99 ^ (x1F9A ^ (x1F9B ^ (x1F9C ^ t5)))))));
  x21AC_p = &p_e0;
  d62 = 0x20;
  while (1) {
    if (d62 >= 0x2C /*signed*/) break;
    checksum = checksum ^ *[x21AC_p + {rlc(d62, d62 < 0x2C /*signed*/) - rlc(d62, d62 < 0x2C /*signed*/) - CY((d62 & 0x80)),d62} - 32];
    x[{rlc(d62, carry({rlc(d62, d62 < 0x2C /*signed*/) - rlc(d62, d62 < 0x2C /*signed*/) - CY((d62 & 0x80)),d62}, 0xFFE0)) - rlc(d62, carry({rlc(d62, d62 < 0x2C /*signed*/) - rlc(d62, d62 < 0x2C /*signed*/) - CY((d62 & 0x80)),d62}, 0xFFE0)) - CY((d62 & 0x80)),5} + (d62 + 0x1D00)] = *[x21AC_p + {rlc(d62, d62 < 0x2C /*signed*/) - rlc(d62, d62 < 0x2C /*signed*/) - CY((d62 & 0x80)),d62} - 32];
    d62++;
  }
  d62 = 0x2C;
  while (1) {
    if (d62 >= 0x2F /*signed*/) break;
    checksum = checksum;
    x[{rlc(d62, d62 < 0x2F /*signed*/) - rlc(d62, d62 < 0x2F /*signed*/) - CY((d62 & 0x80)),5} + (d62 + 0x1D00)] = 0;
    d62++;
  }
}

/* 08B2C  first 15h bytes of a stored record  called from 38D7 52E4 61CF */
void header_store(R7)
{
  x3E42 = R7;
  x2413_w = x2413_w;
  bank0_write(x3E42, ?(), ?());
  d62 = 5;
  while (1) {
    if ((d62 < 0 /*signed*/)) break;
    x2413_w = x2413_w;
    bank0_write(x[{rlc(d62, d62 < 0 /*signed*/) - rlc(d62, d62 < 0 /*signed*/) - CY((d62 & 0x80)),0x0C} + (d62 + 0x2100)], ?(), ?());
    d62--;
  }
  x2413_w = x2413_w;
  bank0_write(battery >> 1, ?(), ?());
  if (x3E42 != 0x44) {
    if (x3E42 != 0x53) {
      if (x3E42 == 0x41) {
        x21A9_w = x1F40_w;
      }
    } else {
      x21A9_w = p_survey_period;
    }
  } else {
    x21A9_w = p_dose_period;
  }
  x2130_p = &x21A9;
  x2413_w = x2413_w;
  bank0_write(*[x2130_p + 1], ?(), ?());
  x2413_w = x2413_w;
  bank0_write(*[x2130_p], ?(), ?());
  x2413_w = x2413_w;
  bank0_write(p_range, ?(), ?());
  x2413_w = x2413_w;
  bank0_write(gain, ?(), ?());
  x21A9 = BYTE1(int(10f *. stab_peak_l));
  x21AA = LO(int(10f *. stab_peak_l));
  x2130_p = &x21A9;
  x2413_w = x2413_w;
  bank0_write(*[x2130_p + 1], ?(), ?());
  x2413_w = x2413_w;
  bank0_write(*[x2130_p], ?(), ?());
  x21A9 = BYTE1(int(10f *. stab_fwhm_l));
  x21AA = LO(int(10f *. stab_fwhm_l));
  x2130_p = &x21A9;
  x2413_w = x2413_w;
  bank0_write(*[x2130_p + 1], ?(), ?());
  x2413_w = x2413_w;
  bank0_write(*[x2130_p], ?(), ?());
  if (p_dose_unit != 1) {
    if (p_dose_unit == 2) goto L8DA7;
    if (p_dose_unit != 0) goto L8DAF;
    x3E42 = 0x52;
  } else {
    x3E42 = 0x47;
    goto L8DB5;
L8DA7:
    x3E42 = 0x53;
    goto L8DB5;
L8DAF:
    x3E42 = 0x49;
  }
L8DB5:
  x2413_w = x2413_w;
  bank0_write(x3E42, ?(), ?());
  x21AC_p = &x1F99;
  x2413_w = x2413_w;
  bank0_write(*[x21AC_p + 3], ?(), ?());
  x2413_w = x2413_w;
  bank0_write(*[x21AC_p + 2], ?(), ?());
  x2413_w = x2413_w;
  bank0_write(*[x21AC_p + 1], ?(), ?());
  x2413_w = x2413_w;
  bank0_write(*[x21AC_p], ?(), ?());
}

/* 08E9D */
void state_nicd_cond()
{
  if (p_nicd != 0) {
    batt_on = 0;
    clock_on = 0;
    lcd_clear_text();
    gfx_clear();
    gfx_show();
    slave_reset();
    power_bit(1);
    text_pos(0, 5);
    print("NiCd DISCHARGING");
    while (1) {
      d5A_w = 0;
      while (1) {
        if (d5A_w >= 0xC350) {
          break;
        }
        A = d5B ^ 0xC8;
        if (d5B == 0xC8) {
          A = d5A ^ 0xAF;
        }
        if (A == 0) {
          battery_measure();
          i = battery >> 1;
          if (battery >> 1 != j) {
            text_pos(5, 7);
            j = i;
            sprintf(&text_buf, "%2bu.%1buV", i / 0x0A, i - LO(i / 0x0A * 0x000A));
            print(&text_buf);
          }
        }
        if (key_count != 0) {
          t1 = key_get();
          key = t1;
          sprintf(&msg_buf, "*C%c%c", 0, key);
          remote_send4(&msg_buf);
          if (key == 0x33) {
            power_bit(key ^ 0x33);
            goto_state(&next_state);
          }
        }
        d5B++;
        if (d5B == 0) {
          d5A++;
        }
      }
      if (0x14 >= i) break;
    }
    text_pos(4, 7);
    print("FINISHED");
    power_bit(0);
    slave_cmd(0x53);
    t2 = slave_read(1);
    R5 = BYTE2(t2);
    R6 = 0;
    while (1) {
      t3 = wait_key({R6,0xD5}, R5);
      R5 = BYTE2(t3);
      R6 = BYTE1(t3);
    }
  }
  goto_state(&next_state);
}

/* 08FC2  self test 'T', range relay state 'G', switch if needed (R7: 0 = 1.5 MeV, 1 = 3 MeV)  called from 1E4E 5132 5F63 72AA */
R6 range_set(R7, R0)
{
  x3E43 = R7;
  slave_cmd(0x54);
  TR0 = 0;
  t1 = slave_read(2);
  if (t1 != 0) {
    TR0 = 1;
    slave_reset();
    TR0 = 0;
    slave_cmd(0x54);
    t2 = slave_read(2);
    if (t2 != 0) {
      TR0 = 1;
      slave_cmd(0x53);
      return;
    }
  }
  slave_cmd(0x47);
  t3 = slave_read(2);
  i = t3;
  TR0 = 1;
  slave_cmd(0x53);
  R6 = 0;
  while (1) {
    if (!P3.4) continue;
  }
  if (x3E43 != 1) {
    if (x3E43 == 0) {
      if (i == 0) {
        latch1_bit5_pulse();
      }
    }
  } else {
    if (i != 0) {
      latch1_bit7_pulse();
    }
  }
}

/* 0902D  day, hour, minute, second as seconds  called from 1B68 5FC3 7A35 */
R4R5R6R7 clock_seconds()
{
  rtc_control = 0x40;
  t1 = bcd_to_bin(rtc_sec);
  d51_l = t1;
  t2 = {d51,d52,d53,t1};
  t3 = bcd_to_bin(rtc_min);
  d51_l = t2 + t3 * 60;
  t4 = bcd_to_bin(rtc_hour);
  d51_l = t2 + t3 * 60 + t4 * 3600;
  t5 = bcd_to_bin(rtc_date);
  d51_l = t2 + t3 * 60 + t4 * 3600 + t5 * 86400;
  rtc_control = 0;
  return t2 + t3 * 60 + t4 * 3600 + t5 * 86400;
}

/* 090C8  put the old gain back after a failed stabilisation  called from 7397 744C 760D 7A5B */
R5R6 stab_restore(C)
{
  p_ana_livetime = x21F8;
  gain = x2133;
  gain_f_l = x1D00_l;
  t1 = dac_write(0x1CD6, x2133);
  p_ana_time_w = x3DFC_w;
  return {BYTE3(t1),BYTE2(t1),BYTE1(t1),x3DFD};
}

/* 090FB */
void state_library(R6)
{
  lcd_clear_text();
  text_pos(0, 2);
  print(" LIBRARY IN USE ");
  text_pos(0, 4);
  print(&library);
  d5A_w = 0x0011;
  j_w = 5;
  while (1) {
    if (x[&library + d5A_w] == 0xFF) break;
    text_pos(j, i);
    print(x:(0xE00C + d5A_w));
    t1 = j + 8;
    j += 8;
    if ((8 < t1)) {
      j_w = i + 1;
      if ((0x0D < i)) {
        text_pos(5, 0x0F);
        print("-more-");
        t2 = wait_key({R6,0xB2}, 0x0F);
        lcd_clear_text();
        i = 5;
        R6 = HI(t2);
      }
    }
    t3 = carry(0x14, d5B);
    d5B += 0x14;
    d5A += CY(t3);
  }
  text_pos(0, 0x0E);
  print("LONG PRESS DOWN   TO CONTINUE   ");
  wait_key({R6,0xB2}, 0x0E);
  goto_state(&next_state);
}

/* 091AE */
void state_spec_scan(R6)
{
  lcd_clear_text();
  A = spec_count;
  if (spec_count == 0) {
    A = x3DE6;
  }
  if (A == 0) {
    text_pos(A, 6);
    print("NO SPECTRA SAVED");
    text_pos(0, 8);
    print("   IN MEMORY    ");
    text_pos(0, 0x0E);
    print("LONG PRESS DOWN   TO CONTINUE   ");
    wait_key({R6,0xB2}, 0x0E);
    goto_state(&next_state);
    return;
  }
  i = 0;
  d5A_w = 0;
  while (1) {
    if (d5A_w >= rec_count_w) {
      break;
    }
    t1 = bank0_read(x[{LO(d5A * 3) + HI(d5B * 3 + 0x2583),d5B * 3 + 0x83} + 1], x[{LO(d5A * 3) + HI(d5B * 3 + 0x2583),d5B * 3 + 0x83} + 2]);
    if (t1 == 0x41) {
      t2 = x[{LO(d5A * 3) + HI(d5B * 3 + 0x2583),d5B * 3 + 0x83} + 1]_w;
      x[0x38D2 + {HI(i * 9),LO(i * 9)}] = x[{LO(d5A * 3) + HI(d5B * 3 + 0x2583),d5B * 3 + 0x83}];
      x[0x38D3 + {HI(i * 9),LO(i * 9)}]_w = t2;
      j = 1;
      while (1) {
        if ((6 < j)) break;
        t3 = bank0_read(HI(x[{LO(d5A * 3) + HI(d5B * 3 + 0x2583),d5B * 3 + 0x83} + 1]_w + j), x[{LO(d5A * 3) + HI(d5B * 3 + 0x2583),d5B * 3 + 0x83} + 2] + j);
        x[{HI(i * 9),LO(i * 9)} + 0x38D4 + j] = t3;
        j++;
      }
      i++;
    }
    d5B++;
    if (d5B == 0) {
      d5A++;
    }
  }
  i = 0;
  gfx_pos(0x0B, 4);
  gfx_row(0x21B4, DPH1DPL1, 3);
  gfx_pos(0x0C, 4);
  gfx_row(0x21B4, DPH1DPL1, 0xFF);
  gfx_pos(0x0D, 4);
  gfx_row(0x21B4, DPH1DPL1, 0xFF);
  gfx_pos(0x0E, 4);
  gfx_row(0x21B4, DPH1DPL1, 0xFF);
  gfx_show();
  while (1) {
    key = 0;
    lcd_clear_text();
    text_pos(1, 4);
    sprintf(&text_buf, "SPECTRUM #%4bu", i + 1);
    print(&text_buf);
    text_pos(4, 7);
    sprintf(&text_buf, "%02bx/%02bx/%02bx", x[0x38D5 + {HI(i * 9),LO(i * 9)}], x[0x38D6 + {HI(i * 9),LO(i * 9)}], x[0x38D7 + {HI(i * 9),LO(i * 9)}]);
    print(&text_buf);
    text_pos(4, 9);
    t4 = sprintf(&text_buf, "%02bx:%02bx:%02bx", x[0x38D8 + {HI(i * 9),LO(i * 9)}], x[0x38D9 + {HI(i * 9),LO(i * 9)}], x[0x38DA + {HI(i * 9),LO(i * 9)}]);
    print(&text_buf);
    R5 = BYTE2(t4);
    R6 = BYTE1(t4);
    while (1) {
      t5 = idle(R6, R5);
      if (key_count == 0) {
        R5 = BYTE2(t5);
        R6 = BYTE1(t5);
      } else {
        t6 = key_get();
        key = t6;
        sprintf(&msg_buf, "*C%c%c", 0, key);
        t7 = remote_send4(&msg_buf);
        if (key != 0x31) {
          if (key == 0x33) goto L947E;
          if (key == 0xB2) goto L9487;
          if (key != 0x30) {
            R5 = BYTE2(t7);
            R6 = BYTE1(t7);
          } else {
            i--;
            R5 = BYTE2(t7);
            R6 = BYTE1(t7);
            if (i == 0xFF) {
              i = x3DE6 - 1;
            }
            key = 0x51;
          }
        } else {
          i++;
          R5 = x3DE6;
          R6 = BYTE1(t7);
          if (i == x3DE6) {
            if (0 == spec_count) {
              i = 0;
            }
          }
          key = 0x51;
          goto L967A;
L947E:
          goto_state(&next_state);
L9487:
          x1F3B = p_range;
          x2130_p = 0x040041;
          t8 = bank0_read(HI(x[0x38D3 + {HI(i * 9),LO(i * 9)}]_w + 8), x[0x38D4 + {HI(i * 9),LO(i * 9)}] + 8);
          *(x2130_p + 1) = t8;
          t9 = bank0_read(HI(x[0x38D3 + {HI(i * 9),LO(i * 9)}]_w + 9), x[0x38D4 + {HI(i * 9),LO(i * 9)}] + 9);
          *(x2130_p) = t9;
          x2130_p = &p_range;
          t10 = bank0_read(HI(x[0x38D3 + {HI(i * 9),LO(i * 9)}]_w + 0x000A), x[0x38D4 + {HI(i * 9),LO(i * 9)}] + 0x0A);
          *(x2130_p) = t10;
          d5C_l = 0x00150000;
          while (1) {
            if (d5E >= 1) {
              break;
            }
            x2130_w = HI(d5E_w * 2 + 5) + 0x0200;
            x2132 = d5F * 2 + 5;
            d5D++;
            R2R1 = x[0x38D3 + {HI(i * 9),LO(i * 9)}]_w;
            A = d5D;
            R6 = d5C;
            if (d5D == 0) {
              d5C++;
            }
            t11 = bank0_read(HI({R2,A - 1} + R6R1), A - 1 + R1);
            *(x2130_p + 1) = t11;
            d5D++;
            R2R1 = x[0x38D3 + {HI(i * 9),LO(i * 9)}]_w;
            A = d5D;
            R6 = d5C;
            if (d5D == 0) {
              d5C++;
            }
            t12 = bank0_read(HI({R2,A - 1} + R6R1), A - 1 + R1);
            *(x2130_p) = t12;
            d5F++;
            if (d5F == 0) {
              d5E++;
            }
          }
          x2186_w = seconds_w;
          x3E06_l = x0007_w;
          x3E06_l = x3E06_l * 65536;
          t13 = HI(x3E08_w + x0005_w);
          t14 = BYTE2(x3E07_p + x0005_w);
          x3E06_l += x0005_w;
          x0005_l = 0;
          x218C = i + 1;
          x218B = rlc(0, carry(i, 1));
          peak_count_w = 0;
          24.1 = 1;
          26.2 = 1;
          x1F3D_w = 0x0206;
          goto_address(c:state_see_spectrum);
          R5 = t14;
          R6 = t13;
        }
      }
L967A:
      if (key == 0x51) break;
    }
  }
}

/* 09687  mean of the last results  called from 7880 7921 */
R4R5R6R7 fwhm_average(R4R5R6R7)
{
  A = x1F76;
  R0 = 2;
  R6 = x1F75;
  while (1) {
    t1 = R0 - 1 != 0;
    R0 = R0 - 1;
    R6 = HI(R6A * 2);
    A = A * 2;
    if (t1) continue;
  }
  x[0x3E14 + R6A]_l = pushed;
  t2 = x1F8F + 1;
  x1F8F++;
  if (t2 == 0) {
    x1F8E++;
  }
  t3 = x1F76 + 1;
  x1F76++;
  if (t3 == 0) {
    x1F75++;
  }
  if ((4 < x1F75_w)) {
    x1F75_w = 0;
  }
  x3E46_l = 0;
  x3E44_w = 0;
  while (1) {
    if (x3E44_w >= x1F8E_w) break;
    A = x3E45;
    R0 = 2;
    R6 = x3E44;
    while (1) {
      t4 = R0 - 1 != 0;
      R0 = R0 - 1;
      R6 = HI(R6A * 2);
      A = A * 2;
      if (t4) continue;
    }
    x3E46_l = pushed +. x[0x3E14 + R6A]_l;
    t5 = x3E45 + 1;
    x3E45++;
    if (t5 == 0) {
      x3E44++;
    }
  }
  x3E46_l = x3E46_l /. float(x1F8E_w);
  if ((4 < x1F8E_w)) {
    x1F8E_w = 4;
  }
  return x3E46_l;
}

/* 0990E */
void isr_serial0(DPHDPL, A)
{
  RS0 = 1;
  RS1 = 0;
  if (!P1.4) {
    22.2 = 0;
  } else {
    22.2 = 1;
  }
  if (!P1.5) {
    22.3 = 0;
  } else {
    22.3 = 1;
  }
  P1.4 = 1;
  P1.5 = 1;
  if (!RI_0) {
    if (TI_0) goto L9942;
    while (1) {
      tx_pending = 0;
L993F:
      goto L9A2D;
L9942:
      TI_0 = 0;
      if (!tx_busy) continue;
    }
    if (x20FA == 5) {
      d50 = c[x20FB_w];
      DPHDPL = x20FB_w;
    } else {
      if (x20FA != 2) goto L993F;
      d50 = x[x20FB_w];
      DPHDPL = x20FB_w;
    }
    SBUF0 = d50;
    x20FB_w = DPHDPL + 1;
    if (x1F63 == d0F) {
      if (x1F64 == d0E) {
        tx_busy = 0;
      }
    }
  } else {
    d50 = SBUF0;
    if (!20.5) {
      x[x2415_w] = d50;
      rx_count++;
      R6 = x2416 + 1;
      R7 = HI(x2415_w + 1);
      if (x1F44 == d0F) {
        if (x1F45 == d0E) {
          R6R7 = 0x9D1F;
        }
      }
      x2415 = R7;
      x2416 = R6;
    } else {
      if (d50 == 0x55) {
        SBUF0 = 0x2A;
      } else {
        A = d50;
        if (d50 == 0x4D) {
          EA = 0;
          RS0 = 0;
          RS1 = 0;
          restore_settings();
          restart_menu();
        }
        if (A == 0x52) {
          remote = 0;
          20.5 = 0;
          com_active = 0;
        } else {
          if (A != 0x10) {
            if (A - 0x10 != 1) {
              if (A - 0x10 != 2) {
                if (A - 0x10 != 3) {
                  if (d50 != 0x30) {
                    if (d50 - 0x30 != 1) {
                      if (d50 - 0x30 != 2) {
                        if (d50 - 0x30 != 3) {
                          if (d50 != 0xB2) {
                            if ((d50 < 0x41)) {
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          } else {
            if (4 >= key_count) {
              key_put(d50);
              TR0 = 1;
            }
          }
        }
      }
    }
    RI_0 = 0;
  }
L9A2D:
  PSW = POP();
  if (!22.2) {
    P1.4 = 0;
  } else {
    P1.4 = 1;
  }
  if (!22.3) {
    P1.5 = 0;
  } else {
    P1.5 = 1;
  }
  return /*RETI*/;
}

/* 09A4C  timer 0, 50 ms (1 ms while a key is held) */
void isr_tick(R6R7, DPHDPL, R5, A, B)
{
  TR0 = 0;
  TH0 = 0x3C;
  TL0 = 0xB5;
  TR0 = 1;
  RS1 = 1;
  RS0 = 0;
  if (!P1.4) {
    22.6 = 0;
  } else {
    22.6 = 1;
  }
  if (!P1.5) {
    22.7 = 0;
  } else {
    22.7 = 1;
  }
  P1.4 = 1;
  P1.5 = 1;
  if (!21.0) {
    if (dose_running) {
      SBUF1 = 0x59;
      t1 = slave_read(0x000A);
      slave_err = LO(t1);
      R6R7 = LO(t1);
      R5 = BYTE2(t1);
      if (!slave_first_done) goto L9AB6;
      t2 = dose_add();
      23.7 = 0;
      R6R7 = t2;
      if (beep_left == 0) {
        23.7 = 1;
      }
    } else {
      if (ana_running) {
        if (slave_first_done) {
        }
      } else {
L9AB6:
        goto L9BC0;
      }
    }
    if (d3C != 0) {
      if (d3C == 1) goto L9B3E;
      if (d3C != 2) {
        if (d3C == 3) goto L9ACC;
        goto L9B96;
      }
      goto L9B66;
L9ACC:
      goto L9B7F;
    }
    if (!P3.3) {
      d39--;
      if (d39 == 0) {
        d34 = (rl(P1, 2) & 3) + 0x10;
        if (((rl(P1, 2) & 3) + 0x10 < 0x12)) goto L9B01;
        if (d34 != 0x12) goto L9B21;
        d3C = 2;
        if ((4 < key_count)) goto L9AFE;
        t3 = d34;
        key_put(d34);
        d39 = 0x0A;
        R7 = t3;
      }
    }
    goto L9BC0;
L9AFE:
    goto L9BAE;
L9B01:
    while (1) {
      d3C = 1;
      if (4 >= key_count) {
        key_put(d34);
        t4 = d34 + 0x20;
        key_put(d34 + 0x20);
        d39 = 5;
        R7 = t4;
        goto L9BC0;
      }
      goto L9BAE;
L9B21:
      d3C = 3;
      if (4 >= key_count) {
        key_put(d34);
        t5 = d34 + 0x20;
        key_put(d34 + 0x20);
        R7 = t5;
      }
      d39 = 0x14;
      goto L9BC0;
L9B3E:
      if (P3.3) goto L9B9C;
      d39--;
      if (d39 != 0) goto L9BC0;
      A = d45;
      if (d45 == 0x0F) {
        A = 0x0E;
      }
      d45 = A + 1;
      key_step = c[0x9B56 + A + 1];
    }
L9B66:
    if (!P3.3) {
      d39--;
      if (d39 != 0) goto L9B7C;
      key_put(0xB2);
      R7 = 0xB2;
    } else {
      key_put(0x32);
      R7 = 0x32;
      goto L9B9C;
L9B7C:
      while (1) {
        goto L9BC0;
L9B7F:
        if (P3.3) goto L9B9C;
        d39--;
        if (d39 != 0) continue;
      }
      EA = 0;
      RS0 = 0;
      RS1 = 0;
      TR2 = 0;
      restore_settings();
      t6 = power_off_countdown();
      t7 = restart_menu();
      R5 = BYTE2(t6);
      R6 = BYTE1(t6);
      R7 = t7;
L9B96:
      if (P3.3) {
L9B9C:
        d3C = 0;
        key_step = 1;
        d34 = 0;
        d45 = 0;
        d39 = 1;
        goto L9BC0;
      }
    }
L9BAE:
    d3C = 4;
    key_step = 1;
    d34 = 0;
    d45 = 0;
    d39 = 1;
L9BC0:
    d4A--;
    if (d4A != 0) {
      if (batt_on) {
        if (d4A == 0x0A) {
          24.6 = 0;
          battery_measure();
          if (p_nicd != 0) {
            R1 = 0x28;
          } else {
            R1 = 0x20;
          }
          if (battery != R1) {
            if (battery >= R1) goto L9C05;
            restore_settings();
            t8 = restart_menu();
            R7 = t8;
          }
          24.6 = 1;
          if (!26.1) {
            26.1 = 1;
            beep(0x42);
            R7 = 0x42;
          }
        }
        if (d4A == 0x0B) {
          if (!23.6) {
            battery_draw(R6R7, R5);
          }
        }
      }
L9C05:
      goto L9CC8;
    }
    d68--;
    d4A_w = timer1s - 1 + 0x1400;
    if (backlight_s != 0) {
      backlight_s--;
    }
    if (ana_running) {
      if (p_ana_livetime == 0) {
        TMOD = TMOD | 9;
      }
      SBUF1 = 0x4D;
      t9 = slave_read(0x020A);
      slave_err = t9;
      if (!slave_first_done) {
        seconds_w = 0;
        EX1 = 0;
        d34 = 0;
        d45 = 0;
        d39 = 1;
        d3C = 0;
        23.4 = 1;
        slave_first_done = 1;
        goto L9CC8;
      }
      second_flag = 1;
      t10 = HI(seconds_w + 1);
      seconds = HI(seconds_w + 1);
      t11 = d42 + 1;
      d42++;
      if (p_ana_time == t10) {
        if (xFE02 == t11) {
          ana_running = 0;
          slave_first_done = 0;
          TMOD = TMOD & 0xF7;
          IE1 = 0;
          EX1 = 1;
        }
      }
    }
    if (dose_running) {
      if (!slave_first_done) {
        d42 = 0;
        slave_first_done = 1;
        EX1 = 0;
        d34 = 0;
        d45 = 0;
        d39 = 1;
        d3C = 0;
        SBUF1 = 0x59;
        t12 = slave_read(0x000A);
        slave_err = t12;
      } else {
        dose_tick();
        seconds_draw();
        22.1 = 1;
        t13 = d42 + 1;
        d42++;
        if (t13 == p_survey_period) {
          d42 = 0;
          21.7 = 1;
        }
      }
    }
    if (clock_on) {
L9CC5:
      clock_draw();
    }
L9CC8:
    goto L9E1D;
  }
  TR0 = 0;
  TH0 = 0xFC;
  TL0 = 0x26;
  TR0 = 1;
  if (d3C == 0) goto L9CEB;
  if (d3C == 1) goto L9D55;
  if (d3C == 2) goto L9D55;
  if (d3C != 3) {
    goto L9DCF;
  }
  goto L9DAA;
L9CE8:
  while (1) {
    goto L9E1D;
L9CEB:
    24.2 = 0;
    d3B = 4;
    if (!P3.3) goto L9CFC;
    while (1) {
      d39_w = d3A - 1 + 0x1E00;
      if (d3A != 0) goto L9CE8;
      goto L9E14;
L9CFC:
      d35 = d34;
      d34 = P1 & 0xC0;
      if ((P1 & 0xC0) != d35) continue;
    }
    d3A = 0x64;
    d39--;
    if (d39 != 0) continue;
  }
  if (4 == key_count) {
    d3A = 0x64;
    d3C = 4;
  } else {
    d3C = rl(d34, 2) & 3;
    d3C++;
    t14 = (rl(d34, 2) & 3) + 0x10;
    key_put((rl(d34, 2) & 3) + 0x10);
    key_step = 1;
    d45 = 0;
    if (t14 != 0x12) {
      key_put((rl(d34, 2) & 3) + 0x30);
    }
    24.2 = 0;
    d39_p = 0xFFC804;
    goto L9E1D;
    while (1) {
      goto L9E1D;
L9D55:
      if (!P3.3) {
        if (21.1) goto L9D9E;
        d39--;
        if (d39 != 0) continue;
        d39 = 0xFF;
        if (key_count == 4) {
          d39 = 1;
          goto L9E1D;
        }
        t15 = (rl(d34, 2) & 3) + 0x10;
        key_put((rl(d34, 2) & 3) + 0x10);
        key_put(t15 + 0x20);
        A = d45;
        if (d45 == 0x0F) {
          A = 0x0E;
        }
        d45 = A + 1;
        key_step = c[0x9B56 + A + 1];
        goto L9E1D;
      }
      d3A = 0x64;
      d3C = 4;
      d45 = 0;
      goto L9E1D;
L9D9E:
      d3A--;
      if (d3A != 0) continue;
    }
    d3A = 0xC8;
    goto L9E1D;
    while (1) {
      goto L9E1D;
L9DAA:
      if (P3.3) goto L9DBE;
      d39--;
      if (d39 != 0) continue;
      d39_w = d3A - 1 + 0x0100;
      if (d3A != 0) continue;
    }
    key_put(0xB2);
    goto L9DC3;
L9DBE:
    key_put(0x32);
L9DC3:
    d3A = 0x64;
    d3C = 4;
    goto L9E1D;
    while (1) {
      goto L9E1D;
L9DCF:
      if (!P3.3) goto L9DE5;
      if (!24.2) {
        24.2 = 1;
        d3A_w = 0x6404;
      }
      d3A--;
      if (d3A != 0) continue;
    }
    24.2 = 0;
    goto L9E14;
L9DE5:
    if ((rl(P1, 2) & 3) == 3) {
      d39--;
      if (d39 == 0) {
        d39 = 0xFF;
        d3B--;
        if (d3B == 0) {
          EA = 0;
          RS0 = 0;
          RS1 = 0;
          TR2 = 0;
          restore_settings();
          power_off_countdown();
          restart_menu();
        }
      }
    } else {
      d3A_w = 0x6404;
    }
    goto L9E1D;
L9E14:
    21.0 = 0;
    IE1 = 0;
    EX1 = 1;
  }
L9E1D:
  if (21.0) {
    d60--;
    if (d60 != 0) goto L9E35;
    d60 = 0x32;
  }
  if (dose_running) {
    if (d61 != 0) {
      d61--;
    }
  }
  if (timer55 != 0) {
    timer55--;
  }
L9E35:
  if (!22.6) {
    P1.4 = 0;
  } else {
    P1.4 = 1;
  }
  if (!22.7) {
    P1.5 = 0;
  } else {
    P1.5 = 1;
  }
  PSW = POP();
  return /*RETI*/;
}

/* 09E5A  INT1: button pressed */
void isr_key()
{
  ET0 = 0;
  EX1 = 0;
  d3C = 0;
  d34_w = 0xFFFF;
  d39_w = 0x1E64;
  d60 = 0x32;
  TR0 = 0;
  TH0 = 0xFC;
  TL0 = 0x26;
  21.0 = 1;
  21.1 = 0;
  TF0 = 0;
  ET0 = 1;
  TR0 = 1;
  return /*RETI*/;
}

/* 09E83 */
void isr_watchdog_beep(A, C)
{
  if (!remote) {
    if (!com_active) {
      EA = 0;
      TA = 0xAA;
      TA = 0x55;
      WDIF = 0;
      EA = 1;
      t1 = (d43 >> 0 & 1);
      d43 = rrc(d43, C);
      if (!t1) {
        TR2 = 0;
      } else {
        TR2 = 1;
      }
      beep_left--;
      if (beep_left != 0) goto L9EB3;
      TR2 = 0;
      T2MOD = 0;
      P1.0 = 1;
    }
  }
  EWDI = 0;
L9EB3:
  PSW = POP();
  return /*RETI*/;
}

/* 09EB8  called from 00D5 */
void hw_init()
{
  P2 = 0;
  P1.6 = 1;
  P1.7 = 1;
  P3.3 = 1;
  key_in_p = 0x2D2D00;
  21.0 = 0;
  21.1 = 0;
  R2R1 = 0xFA00;
  R0 = 0;
  while (1) {
    t1 = R0 - 1 != 0;
    R0 = R0 - 1;
    if (t1) continue;
    while (1) {
      t2 = R1 - 1 != 0;
      R1 = R1 - 1;
      if (t2) continue;
    }
    t3 = R2 - 1 != 0;
    R2 = R2 - 1;
    if (t3) continue;
  }
  sel_latch1();
  x[R0] = 0x10;
  latch1_copy = 0x10;
  sel_ram();
  sel_latch0();
  x[R0] = 0xD5;
  latch0_copy = 0xD5;
  sel_ram();
  x0002 = SP - 2;
  IT1 = 1;
  EX1 = 0;
  d4A = 0x14;
  TH0 = 0x3C;
  TL0 = 0xB5;
  CKCON = CKCON & 0xF7;
  TMOD = TMOD & 0xF0;
  TMOD = TMOD | 1;
  PT0 = 1;
  ET0 = 1;
  TR0 = 1;
  sel_latch0();
  t4 = latch0_copy | 0x20;
  latch0_copy = latch0_copy | 0x20;
  x0002 = t4;
  sel_ram();
  R0 = 0x1E;
  while (1) {
    R1 = 0x64;
    while (1) {
      t5 = R1 - 1 != 0;
      R1 = R1 - 1;
      if (t5) continue;
    }
    t6 = R0 - 1 != 0;
    R0 = R0 - 1;
    if (t6) continue;
  }
  EA = 1;
  lcd_init();
}

/* 09F2F  jump to a state record {letter, address, menu, ...}, never returns  called from 03D5 0768 078A 0E21 19E7 1ABA 1CFB 1E3A and 35 more */
R5R6 goto_state(R3R2R1)
{
  if (R3 != 2) {
    next_state_p = c[R2R1 + 3]_p;
    if (remote) {
      if (0x53 == c[R2R1]) {
        i = 0;
        R0 = c[R2R1];
      } else {
        R0 = c[R2R1];
        if (0x54 == c[R2R1]) {
          i = x[0x1F46 + menu_no];
        }
      }
      msg_buf_w = R0 + 0x2A00;
      x2194 = menu_no;
      x2195 = i;
      com_send(4, &msg_buf);
      com_wait_tx();
    }
    goto *({POP(),POP()} + 0);
  }
  if (x[R2R1] == 0x54) {
    menu_no = x[R2R1 + 2];
    DPHDPL = cC60C_w + 1;
    if (remote) {
      msg_buf_w = c[cC60C_w] + 0x2A00;
      x2194 = menu_no;
      x2195 = x[0x1F46 + menu_no];
      com_send(4, &msg_buf);
      com_wait_tx();
    }
    goto *(c[DPHDPL]_w + 0);
  }
  goto *(x[R2R1 + 1]_w + 0);
}

/* 0A03E  called from 1D05 3133 9677 */
void goto_address(R2, R1)
{
  goto *(R2R1 + 0);
}

/* 0A049  pointer from a table of tables, plus R5  called from 0EDC 1254 12C2 14D6 154B 159D 3D30 3E67 and 3 more */
R1R2R3 table_ptr(R5, R2, R1)
{
  return c[R2R1]_p + R5;
}

/* 0A05F  byte (type 3: word) from a table of tables, plus R5  called from 0B83 0BB0 0F3A 0F69 1093 10D2 1277 12E7 and 2 more */
R6R7 table_value(R5, R2, R1)
{
  DPHDPL = c[R2R1 + 1]_w + R5;
  if (3 == c[R2R1]) {
    R6 = c[DPHDPL];
    DPHDPL = DPHDPL + 1;
  }
  return {R4,R5,R6,c[DPHDPL]};
}

/* 0A084  called from 036B 07F9 0924 7B3C A658 A677 */
void wait_timer55(A)
{
  while (1) {
    if (timer55 != 0) continue;
  }
}

/* 0A0BD  called from 9A26 9AF5 9B0D 9B15 9B2D 9B35 9B6E 9B76 and 6 more */
void key_put(R7)
{
  if (0x33 == key_in) {
    key_in = 0x2D;
  }
  key_in++;
  key_count++;
  d[key_in] = R7;
}

/* 0A0CE  called from 0471 05B7 0C9A 19B0 1D85 2487 3DBE 5EC0 and 10 more */
R7 key_get()
{
  if (key_count == 0) {
    return key_count;
  }
  if (0x33 == key_out) {
    key_out = 0x2D;
  }
  key_out++;
  key_count--;
  return d[key_out];
}

/* 0A0E5  called from 0200 1669 19A3 1A9F 1CF2 1EF0 1FB1 209C and 20 more */
void key_flush()
{
  while (1) {
    if (21.0) continue;
    if (!P3.3) continue;
  }
  key_in_p = 0x2D2D00;
  d34 = 0;
}

/* 0A0F8  called from 52A9 5382 5595 5CB3 7077 */
void sound_on()
{
  if (!remote) {
    if (!com_active) {
      CKCON = CKCON & 0xDF;
      T2CON = 0x00FE;
      RCAP2L = 0;
    }
  }
}

/* 0A10E  called from 5CE3 5EF8 5F25 709C 70CC */
void sound_off()
{
  if (!remote) {
    if (!com_active) {
      TR2 = 0;
      T2MOD = 0;
      P1.0 = 1;
    }
  }
}

/* 0A11C  R7: 'W' and 'T' wait until it ends  called from 0365 0384 0467 0620 0648 1BD4 1F65 2003 and 21 more */
void beep(R7)
{
  if (!remote) {
    if (!com_active) {
      EWDI = 0;
      TR2 = 0;
      CKCON = CKCON & 0x1F;
      CKCON = CKCON | 0x40;
      T2CON = 0x30FE;
      RCAP2L = 0x00FA;
      EA = 0;
      TA = 0xAA;
      TA = 0x55;
      EWT = 0;
      TA = 0xAA;
      TA = 0x55;
      RWT = 1;
      TA = 0xAA;
      TA = 0x55;
      WDIF = 0;
      EA = 1;
      EWDI = 1;
      TR2 = 1;
      beep_left = 6;
      d43 = 0xFF;
      if (R7 != 0x57) goto LA168;
      while (1) {
        if (beep_left != 0) continue;
        goto LA176;
LA168:
        if (R7 != 0x54) break;
        d43 = 0x2A;
      }
      if (R7 == 0x42) {
        d43 = 0x2A;
      }
    }
  }
LA176:
}

/* 0A177  called from 374E 5360 624B 762A 77DE 7ACA 7E25 */
void com_on()
{
  com_active = 1;
  x2205_w = 0x1F9D;
  x2415_w = 0x1F9D;
  rx_count = 0;
  x1F44_w = 0x20C8;
  T2CON = 0x34;
  RCAP2L = 0xD9FF;
  SCON0 = 0x70;
  ES0 = 1;
}

/* 0A1B0  called from 15FA 3855 5EF2 6344 7104 765C 77F1 7AC7 and 2 more */
void com_off()
{
  if (!remote) {
    while (1) {
      if (tx_pending) continue;
    }
    com_active = 0;
    ES0 = 0;
  }
}

/* 0A1BB  called from 07C4 09C7 168C 3852 5378 5A71 5EEF 6263 and 11 more */
void com_wait_tx()
{
  while (1) {
    if (tx_pending) continue;
  }
}

/* 0A1BF  called from 081E 087D 08EA 7ADA */
R7 com_get()
{
  rx_count--;
  R5 = HI(x2205_w + 1);
  R6 = x2206 + 1;
  R7 = x[x2205_w];
  if (x1F44 == HI(x2205_w + 1)) {
    if (x1F45 == R6) {
      R5 = 0x1F;
      R6 = 0x9D;
    }
  }
  x2205 = R5;
  x2206 = R6;
  return R7;
}

/* 0A1F8  called from 07C1 09C4 1689 384F 5375 5A6E 5EEC 6260 and 11 more */
R6 com_send(R4R5, R3R2R1)
{
  x20FA = R3;
  x20FB = R2;
  x20FC = R1;
  x1F63_w = R2R1 + R4R5;
  tx_busy = 1;
  tx_pending = 1;
  ES0 = 1;
  TI_0 = 1;
}

/* 0A21C  called from 02FA */
void slave_link_init()
{
  SMOD_1 = 1;
  SCON1 = 0x90;
}

/* 0A222  R7:R6 = byte count (low, high) into 2208; R7 0 good, 1 timeout, 2 bad checksum  called from 030D 0320 1F0E 522F 607C 7338 864F 8FAE and 6 more */
R5R7 slave_read(R6R7)
{
  EA = 0;
  RI_1 = 0;
  R4R5 = 0x002A;
  DPHDPL = 0x2208;
  DPH1 = 0;
  DPL1 = 0;
  while (1) {
    R2R3 = 0x0032;
    while (1) {
      if (RI_1) goto LA243;
      t1 = R2 - 1 != 0;
      R2 = R2 - 1;
      if (t1) continue;
      t2 = R3 - 1 != 0;
      R3 = R3 - 1;
      if (t2) continue;
    }
    EA = 1;
    return {R4,R5,R6,1};
LA243:
    RI_1 = 0;
    x[DPHDPL] = SBUF1;
    t3 = R7 != DPL1 + 1;
    DPHDPL = DPHDPL + 1;
    DPH1 = HI(DPH1DPL1 + 1);
    DPL1 = DPL1 + 1;
    R4 = R4 ^ R5;
    R5 = SBUF1;
    if (t3) continue;
    if (R6 != DPH1) continue;
  }
  if (R5 != R4) {
    R7 = 2;
  } else {
    R7 = 0;
  }
  EA = 1;
  return R4R5R6R7;
}

/* 0A26C  called from 0306 0319 1F00 1F07 1F2A 1FAE 228D 22F9 and 18 more */
void slave_cmd(R7)
{
  SBUF1 = R7;
}

/* 0A26F  called from 3916 3947 3978 39A6 39F6 3A2A 5969 5997 and 22 more */
void bank0_write(R5, R2, R1, R0)
{
  EA = 0;
  P1.4 = 0;
  P1.5 = 0;
  x[R0] = latch0_copy & 0xFB;
  P1.4 = 1;
  P1.5 = 1;
  x[R2R1] = R5;
  P1.4 = 0;
  P1.5 = 0;
  x[R0] = latch0_copy;
  P1.4 = 1;
  P1.5 = 1;
  EA = 1;
}

/* 0A292  called from 7EF0 7F33 7FE3 868F 9231 929F 94BA 94EC and 3 more */
R7 bank0_read(R2, R1, R0)
{
  EA = 0;
  P1.4 = 0;
  P1.5 = 0;
  x[R0] = latch0_copy & 0xFB;
  P1.4 = 1;
  P1.5 = 1;
  P1.4 = 0;
  P1.5 = 0;
  t1 = x[R2R1];
  x[R0] = latch0_copy;
  P1.4 = 1;
  P1.5 = 1;
  EA = 1;
  return t1;
}

/* 0A2B5  called from 1690 */
void nvram_clear()
{
  sel_ram();
  DPHDPL = 0xFFF7;
  A = 0;
  R0 = x0000;
  R1 = x0001;
  R2 = x0002;
  while (1) {
    x[DPHDPL] = A;
    DPL = DPL - 1;
    if (DPL != 0) continue;
    DPH = DPH - 1;
    if (DPH != 0) continue;
  }
  x0000 = R0;
  x0001 = R1;
  x0002 = R2;
}

/* 0A2DA  called from 02F7 1E51 5135 5F66 72AD 8EB3 8FDA */
void slave_reset(R0)
{
  sel_latch0();
  x[R0] = latch0_copy | 8;
  latch0_copy = latch0_copy | 8;
  R0 = 0;
  R1 = 4;
  while (1) {
    t1 = R0 - 1 != 0;
    R0 = R0 - 1;
    if (t1) continue;
    t2 = R1 - 1 != 0;
    R1 = R1 - 1;
    if (t2) continue;
  }
  x[R0] = latch0_copy & 0xF7;
  latch0_copy = latch0_copy & 0xF7;
  sel_ram();
  R0 = 0;
  R1 = 0x28;
  while (1) {
    if (!P3.4) break;
    t3 = R0 - 1 != 0;
    R0 = R0 - 1;
    if (t3) continue;
    t4 = R1 - 1 != 0;
    R1 = R1 - 1;
    if (t4) continue;
  }
}

/* 0A302  called from 01FD 044F 8EB8 8F6F 8FA2 */
void power_bit(R7, R0)
{
  if (R7 != 0) {
    if (R7 != 1) {
      R2R1 = 0x0F00;
      R0 = 0;
      while (1) {
        if (P3.3) goto LA325;
        t1 = R0 - 1 != 0;
        R0 = R0 - 1;
        if (t1) continue;
        t2 = R1 - 1 != 0;
        R1 = R1 - 1;
        if (t2) continue;
        t3 = R2 - 1 != 0;
        R2 = R2 - 1;
        if (t3) continue;
      }
    }
    sel_latch1();
    x[R0] = latch1_copy | 0x40;
    latch1_copy = latch1_copy | 0x40;
    sel_ram();
    return;
  }
LA325:
  sel_latch1();
  x[R0] = latch1_copy & 0xBF;
  latch1_copy = latch1_copy & 0xBF;
  sel_ram();
}

/* 0A333  called from 01F1 1AD9 8EEE 9BD0 */
void battery_measure()
{
  battery = 0;
  R0 = 0;
  if (P3.5) {
    while (1) {
      if (!P3.5) goto LA341;
      t1 = R0 - 1 != 0;
      R0 = R0 - 1;
      if (t1) continue;
    }
    return;
LA341:
    while (1) {
      battery++;
      if (!P3.5) continue;
    }
    while (1) {
      battery++;
      if (P3.5) continue;
    }
    while (1) {
      battery++;
      if (!P3.5) continue;
    }
    while (1) {
      battery++;
      if (P3.5) continue;
    }
  } else {
    while (1) {
      if (P3.5) goto LA35E;
      t2 = R0 - 1 != 0;
      R0 = R0 - 1;
      if (t2) continue;
    }
    return;
LA35E:
    while (1) {
      battery++;
      if (P3.5) continue;
    }
    while (1) {
      battery++;
      if (!P3.5) continue;
    }
    while (1) {
      battery++;
      if (P3.5) continue;
    }
    while (1) {
      battery++;
      if (!P3.5) continue;
    }
  }
  if (battery >= 0x41) {
    if ((0x86 < battery)) {
      battery = 0x86;
    }
  } else {
    battery = 0x41;
  }
  battery = c[0xA351 + battery];
}

/* 0A3D8  called from 0432 0AE6 1ADC 85C3 9C02 */
R5R6 battery_draw(R6R7, R5)
{
  P1.5 = 0;
  P1.4 = 1;
  x0001 = 0x47;
  P1.5 = 1;
  R1 = battery;
  R3 = x0001;
  R4 = x0001;
  if (24.6) {
    if (!24.7) {
      24.7 = 1;
      R1 = 0;
      goto LA413;
    }
    24.7 = 0;
  }
  if (p_nicd != 0) {
    DPHDPL = 0xA517;
  } else {
    DPHDPL = 0xA4BA;
  }
  battery_bitmap(DPHDPL, LO((R1 - 0x1F) * 3));
LA413:
  P1.5 = 0;
  P1.4 = 1;
  x0001 = 0x4C;
  DPHDPL = 0x100D;
  DPH1 = 0x14;
  DPL1 = 0xDC;
  R2 = 9;
  while (1) {
    if (24.6) {
      if (24.7) {
        battery_bitmap(0xC206, R1);
      }
    }
    x0001 = 0x46;
    x0000 = DPL + 0x10;
    x0000 = HI(DPHDPL + 0x0010);
    x0001 = 0x42;
    x0000 = R7;
    x0000 = R6;
    x0000 = R5;
    P1.5 = 1;
    x[DPH1DPL1 + 0x000D] = R7;
    x[DPH1DPL1 + 0x000E] = R6;
    x[DPH1DPL1 + 0x000F] = R5;
    P1.5 = 0;
    t1 = R2 - 1 != 0;
    DPHDPL = DPHDPL + 0x0010;
    DPH1 = HI(DPH1DPL1 + 0x0010);
    DPL1 = DPL1 + 0x10;
    R2 = R2 - 1;
    if (t1) continue;
  }
  P1.5 = 0;
  x0001 = 0x46;
  x0000 = R4;
  x0000 = R3;
  x0001 = 0x42;
  P1.5 = 1;
  return R4R5R6R7;
}

/* 0A4AD  called from A410 A44F */
R1R5R6R7 battery_bitmap(DPHDPL, R1)
{

}

/* 0A574  called from 99DF 9B93 9BEB 9E05 */
R7 restart_menu()
{
  P1.4 = 1;
  P1.5 = 1;
  slave_cmd(0x53);
  TMOD = TMOD & 0xF7;
  PCON = 0;
  menu_no = 0;
  TR0 = 0;
  TH0 = 0x3C;
  TL0 = 0xB5;
  PSW = 0;
  TR0 = 1;
  SP = x0002;
  TCON = 0;
  EX1 = 1;
  ET0 = 1;
  if (remote) {
    RI_0 = 0;
    ES0 = 1;
  }
  EA = 1;
  return /*RETI*/;
}

/* 0A5B8  called from 1AC0 1AEA 8640 */
R7 latch1_bit4(R7, R0)
{
  t1 = latch1_copy & 0xEF | swap(R7);
  sel_latch1();
  x[R0] = t1;
  latch1_copy = t1;
  sel_ram();
  return swap(R7);
}

/* 0A5CA  called from 99DC 9B8D 9BE8 9DFF */
void restore_settings()
{
  P1.4 = 1;
  P1.5 = 1;
  d21_l = 0;
  d25_p = 0x000000;
  p_ana_livetime = x21F8;
  gain = x2133;
  p_ana_time_w = x3DFC_w;
  gain_f_l = x1D00_l;
}

/* 0A620  called from 1F89 5295 6025 */
void clock_read()
{
  rtc_control = 0x40;
  DPHDPL = 0xFFF9;
  R2 = 2;
  while (1) {
    R1 = 3;
    while (1) {
      x[DPH1DPL1] = x[DPHDPL];
      t1 = R1 - 1 != 0;
      DPHDPL = DPHDPL + 1;
      R1 = R1 - 1;
      if (t1) continue;
    }
    t2 = R2 - 1 != 0;
    DPHDPL = DPHDPL + 1;
    R2 = R2 - 1;
    if (t2) continue;
  }
  rtc_control = 0;
}

/* 0A649  called from 901E */
void latch1_bit5_pulse(R0)
{
  sel_latch1();
  latch1_copy = latch1_copy | 0x20;
  x[R0] = latch1_copy;
  t1 = latch1_copy;
  sel_ram();
  timer55 = 2;
  wait_timer55(t1);
  sel_latch1();
  latch1_copy = latch1_copy & 0xDF;
  x[R0] = latch1_copy;
  sel_ram();
}

/* 0A668  called from 9027 */
void latch1_bit7_pulse(R0)
{
  sel_latch1();
  latch1_copy = latch1_copy | 0x80;
  x[R0] = latch1_copy;
  t1 = latch1_copy;
  sel_ram();
  timer55 = 2;
  wait_timer55(t1);
  sel_latch1();
  latch1_copy = latch1_copy & 0x7F;
  x[R0] = latch1_copy;
  sel_ram();
}

/* 0A687  called from 02D8 1A26 1E42 4AF8 6285 72E4 90E8 */
R5R6 dac_write(DPHDPL, R7, C)
{
  R4R5 = 0x0400;
  R6 = R7 & 0xF0;
  R7 = swap(R7 & 0x0F);
  while (1) {
    t1 = R4 - 1 != 0;
    R4 = R4 - 1;
    t2 = (R5 >> 0 & 1);
    R5 = rrc(R5, (R7 & 0x80));
    R7 = rlc(R7, C);
    C = t2;
    if (t1) continue;
  }
  sel_latch0();
  t3 = latch0_copy | 0x11;
  latch0_copy = latch0_copy | 0x11;
  x[DPHDPL] = t3;
  R0 = 8;
  R7 = swap(R5) | R6;
  while (1) {
    if ((R7 >> 0 & 1)) {
      t4 = latch0_copy & 0xFE;
      latch0_copy = latch0_copy & 0xFE;
      A = t4;
      R7 = R7 >> 1;
    } else {
      t5 = latch0_copy | 1;
      latch0_copy = latch0_copy | 1;
      A = t5;
      R7 = R7 >> 1;
    }
    x[DPHDPL] = A;
    x[DPHDPL] = latch0_copy & 0xEF;
    x[DPHDPL] = latch0_copy & 0xEF | 0x10;
    latch0_copy = latch0_copy & 0xEF | 0x10;
    t6 = R0 - 1 != 0;
    R0 = R0 - 1;
    if (t6) continue;
  }
  t7 = latch0_copy | 0x11;
  latch0_copy = latch0_copy | 0x11;
  x[DPHDPL] = t7;
  sel_ram();
  return R4R5R6R7;
}

/* 0A6E2  called from 9CA4 */
void dose_tick()
{
  t1 = x3DFE;
  x3DFE = 0;
  t2 = x3DFF;
  x3DFF = 0;
  t3 = x3E00;
  x3E00 = 0;
  t4 = x3E01;
  x3E01 = 0;
  x3DE7 = t1;
  x3DE8 = t2;
  x3DE9 = t3;
  x3DEA = t4;
  t5 = carry(x3DE2, t4);
  x3DE2 += t4;
  t6 = carry(x3DE1, t3);
  x3DE1 += t3 + CY(t5);
  t7 = carry(x3DE0, t2);
  x3DE0 += t2 + CY(t6);
  x3DDF += CY(t7);
}

/* 0A722  called from 9A9F */
R6R7 dose_add()
{
  x21A6_w = x2209_w;
  t1 = carry(x3E01, x220A);
  x3E01 += x220A;
  t2 = carry(x3E00, x2209);
  x3E00 += x2209 + CY(t1);
  t3 = carry(x3DFF, 0);
  x3DFF += CY(t2);
  x3DFE += CY(t3);
  t4 = carry(x1CFF, x220C);
  x1CFF += x220C;
  t5 = carry(x1CFE, dead_time);
  x1CFE += dead_time + CY(t4);
  t6 = carry(x1CFD, 0);
  x1CFD += CY(t5);
  x1CFC += CY(t6);
  return {R4,R5,dead_time,x220C};
}

/* 0A771  called from 9EE5 9F14 A2DA A6A0 A787 A7A2 A7C5 A7D7 */
void sel_latch0()
{
  P1.4 = 0;
  P1.5 = 0;
}

/* 0A776  called from 0203 9EE2 9EED 9F1E A2B5 A2F3 A321 A32F and 16 more */
void sel_ram()
{
  P1.4 = 1;
  P1.5 = 1;
}

/* 0A77B  called from A804 A857 A87C A8A7 A8D9 AA27 AA51 AA5E */
void sel_lcd()
{
  P1.4 = 1;
  P1.5 = 0;
}

/* 0A780  called from 9EDA A317 A325 A5C0 A649 A65B A668 A67A */
void sel_latch1()
{
  P1.4 = 0;
  P1.5 = 1;
}

/* 0A785  called from A7FE */
void contrast_down(R0, A)
{
  sel_latch0();
  x[R0] = latch0_copy & 0x9F | 0x20;
  x[R0] = latch0_copy & 0x9F | 0x20 | 0x60;
  t1 = latch0_copy & 0x9F | 0x20 | 0x60;
  sel_ram();
  latch0_copy = t1;
}

/* 0A79C  called from A7F4 */
R5 contrast_up(R5, R0, A)
{
  sel_latch0();
  R5 = 0x3F;
  while (1) {
    x[R0] = latch0_copy & 0x9F | 0x20;
    x[R0] = latch0_copy & 0x9F | 0x20 | 0x60;
    latch0_copy = latch0_copy & 0x9F | 0x20 | 0x60;
    t1 = R5 - 1 != 0;
    R5 = R5 - 1;
    if (t1) continue;
  }
  sel_ram();
  PSW = POP();
}

/* 0A7BF  called from 02D0 0618 0640 1A1E */
R5 contrast_set(R7, R5, R0)
{
  if (backlight_s != 0) {
    sel_latch0();
    t1 = (latch0_copy | 0x40) & 0xDF;
    latch0_copy = (latch0_copy | 0x40) & 0xDF;
    x[R0] = t1;
    sel_ram();
    if (R7 != 0x20) goto LA7ED;
    sel_latch0();
    t2 = latch0_copy | 0x60;
    latch0_copy = latch0_copy | 0x60;
    x[R0] = t2;
    sel_ram();
  } else {
    beep(0x54);
  }
  return;
LA7ED:
  A = 0x20 - R7;
  R1 = 0x20 - R7;
  if (0x20 >= R7) {
    while (1) {
      t3 = contrast_up(R5, A);
      t4 = R1 - 1 != 0;
      R1 = R1 - 1;
      R5 = BYTE2(t3);
      if (t4) continue;
    }
    return;
  }
  A = ~(R1) + 1;
  R1 = ~(R1) + 1;
  while (1) {
    contrast_down(A);
    t5 = R1 - 1 != 0;
    R1 = R1 - 1;
    if (t5) continue;
  }
}

/* 0A804  called from 9F2B */
void lcd_init()
{
  sel_lcd();
  x0000_w = 0x3040;
  x0000 = 0x8F;
  x0000 = 7;
  x0000 = 0x0F;
  x0000 = 0x4A;
  x0000 = 0x7F;
  x0000 = 0x10;
  x0000_w = 0x0044;
  x0000 = 0;
  x0000 = 0;
  x0000 = 0x80;
  x0000 = 0;
  x0000_w = 0x804C;
  x0000_w = 0x105A;
  x0000_w = 0x0046;
  x0000 = 0;
  x0000 = 0;
  lcd_clear_text();
  gfx_clear();
  sel_lcd();
  x0000_w = 0x015B;
  x0000_w = 0x5458;
  x0000_w = 0x045D;
  x0000_w = 0x8659;
  x0000 = 0x14;
  sel_ram();
}

/* 0A879  called from 011D 0372 03DC 040B 0A8B 15E1 1959 1A7C and 22 more */
void lcd_clear_text()
{
  text_home();
  sel_lcd();
  EA = 0;
  x0001 = 0x42;
  EA = 1;
  A = 0x20;
  R0 = 0;
  R1 = 0;
  while (1) {
    x[R0] = A;
    t1 = R1 - 1 != 0;
    R1 = R1 - 1;
    if (t1) continue;
  }
  text_home();
}

/* 0A894  called from 0120 0375 03D9 0408 0A88 15E4 1BE4 8596 and 2 more */
void gfx_clear()
{
  P1.4 = 1;
  P1.5 = 1;
  R2R1 = 0x0800;
  DPHDPL = 0x14CC;
  A = 0;
  while (1) {
    x[DPHDPL] = A;
    t1 = R1 - 1 != 0;
    DPHDPL = DPHDPL + 1;
    R1 = R1 - 1;
    if (t1) continue;
    t2 = R2 - 1 != 0;
    R2 = R2 - 1;
    if (t2) continue;
  }
}

/* 0A8A7  called from A879 A890 */
void text_home()
{
  sel_lcd();
  EA = 0;
  x0001 = 0x4C;
  x0001 = 0x46;
  EA = 1;
  x0000 = 0;
  x0000 = 0;
  sel_ram();
}

/* 0A8D9  (column R7, line R5)  called from 014A 015A 01AF 01BF 02A0 037F 0394 0456 and 184 more */
void text_pos(R7, R5)
{
  sel_lcd();
  EA = 0;
  x0001 = 0x4C;
  x0001 = 0x46;
  EA = 1;
  x0000 = swap(R5 & 0x0F) + R7;
  x0000 = 0;
  sel_ram();
}

/* 0A8F5  called from 0127 0137 0411 0426 0558 0588 05B4 0A1E and 43 more */
void gfx_pos(R7, R5)
{

}

/* 0A910  called from 299A 29B0 29B7 29CC 29D3 2A1D 2A2A 2A3C and 13 more */
void pixel_set(DPHDPL, R7, R5)
{
  x[rr(R7 & 0xF8, 3) + ({HI(R5 * 0x0010),LO(R5 * 0x0010)} + 0x14CC)] = c[0xA94C + (R7 & 7)] | x[rr(R7 & 0xF8, 3) + ({HI(R5 * 0x0010),LO(R5 * 0x0010)} + 0x14CC)];
}

/* 0A954  called from 296D */
void pixel_clear(DPHDPL, R7, R5)
{
  x[rr(R7 & 0xF8, 3) + ({HI(R5 * 0x0010),LO(R5 * 0x0010)} + 0x14CC)] = c[0xA990 + (R7 & 7)] & x[rr(R7 & 0xF8, 3) + ({HI(R5 * 0x0010),LO(R5 * 0x0010)} + 0x14CC)];
}

/* 0A998  called from 055D 057D 05F1 0A23 0A43 1386 13AB 13FA and 14 more */
R5 gfx_row(DPHDPL, R7)
{
  DPH1 = HI(DPH1DPL1 - 0x0010);
  DPL1 = DPL1 - 0x10;
  R5 = 9;
  while (1) {
    x[DPHDPL] = R7;
    t1 = R5 - 1 != 0;
    DPH1 = HI(DPH1DPL1 + 0x0010);
    DPL1 = DPL1 + 0x10;
    R5 = R5 - 1;
    if (t1) continue;
  }
}

/* 0A9CB  called from 041F 0AD3 */
void gfx_bitmap_ref(R3R2R1)
{
  if (R3 == 2) {
    DPHDPL = x[R2R1 + 1]_w;
  } else {
    DPHDPL = c[R2R1 + 1]_w;
  }
  R4R5 = c[DPHDPL]_w;
  R0 = c[DPHDPL];
  DPHDPL = DPHDPL + 2;
  R1 = DPL1;
  R2 = DPH1;
  while (1) {
    x[DPH1DPL1] = c[DPHDPL];
    t1 = R0 - 1 != 0;
    DPHDPL = DPHDPL + 1;
    R0 = R0 - 1;
    if (t1) continue;
    t2 = R5 - 1 != 0;
    R2R1 = R2R1 + 0x0010;
    R0 = R4;
    R5 = R5 - 1;
    if (t2) continue;
  }
}

/* 0A9EB  called from 0130 0140 042F 0AE3 15F4 1621 2AD6 5246 and 23 more */
R5 gfx_bitmap(R2, R1)
{
  R4R5 = c[R2R1]_w;
  DPHDPL = R2R1 + 2;
  R0 = c[R2R1];
  R1 = DPL1;
  R2 = DPH1;
  while (1) {
    x[DPH1DPL1] = c[DPHDPL];
    t1 = R0 - 1 != 0;
    DPHDPL = DPHDPL + 1;
    R0 = R0 - 1;
    if (t1) continue;
    t2 = R5 - 1 != 0;
    R2R1 = R2R1 + 0x0010;
    R0 = R4;
    R5 = R5 - 1;
    if (t2) continue;
  }
}

/* 0AA23  called from 0153 01A8 01B8 01EE 02A9 038D 039D 045F and 198 more */
void print(R3R2R1)
{
  sel_lcd();
  x0001 = 0x42;
  sel_ram();
  DPHDPL = 1;
  while (1) {
    if (R3 == 5) {
      A = c[DPHDPL];
    } else {
      if (R3 != 2) break;
      A = x[DPHDPL];
    }
    if (A == 0) {
      break;
    }
    sel_lcd();
    x0000 = A;
    sel_ram();
    DPHDPL = 0;
  }
}

/* 0AA5E  called from AB38 */
void print_dec3(R7)
{
  sel_lcd();
  EA = 0;
  x0001 = 0x42;
  EA = 1;
  if (R7 / 0x64 == 0) {
    20.2 = 0;
    A = 0x20;
    B = R7 % 0x64;
    R0 = 0;
  } else {
    20.2 = 1;
    A = R7 / 0x64 + 0x30;
    B = R7 % 0x64;
    R0 = 0;
  }
  x[R0] = A;
  A = B / 0x0A;
  B = B % 0x0A;
  if (!20.2) {
    if (A == 0) {
      A = 0x20;
    }
  } else {
    A = A + 0x30;
  }
  x[R0] = A;
  x[R0] = B + 0x30;
  sel_ram();
}

/* 0AA9B  called from 9CC5 */
void clock_draw()
{
  rtc_control = 0x40;
  if (!21.5) {
    21.5 = 1;
    R1 = swap(rtc_hour & 0xF0) + 0x30;
    R2 = (rtc_hour & 0x0F) + 0x30;
    R3 = 0x3A;
    R4 = swap(rtc_min & 0xF0) + 0x30;
    R5 = (rtc_min & 0x0F) + 0x30;
  } else {
    21.5 = 0;
    R1 = swap(rtc_hour & 0xF0) + 0x30;
    R2 = (rtc_hour & 0x0F) + 0x30;
    R3 = 0x20;
    R4 = swap(rtc_min & 0xF0) + 0x30;
    R5 = (rtc_min & 0x0F) + 0x30;
  }
  P1.5 = 0;
  P1.4 = 1;
  x0001 = 0x47;
  t1 = x0001;
  t2 = t1;
  x0000_w = 0x2046;
  x0000_w = 0x004C;
  x0001 = 0x42;
  x0000 = R1;
  x0000 = R2;
  x0000 = R3;
  x0000 = R4;
  x0000 = R5;
  x0001 = 0x46;
  x0000 = t2;
  x0000 = t2;
  x0001 = 0x42;
  P1.5 = 1;
  rtc_control = 0;
}

/* 0AB18  called from 9CA7 */
void seconds_draw()
{
  P1.5 = 0;
  P1.4 = 1;
  x0001 = 0x47;
  t1 = x0001;
  t2 = t1;
  x0000_w = 0x7046;
  x0000_w = 0x004C;
  P1.5 = 1;
  print_dec3(d42 + 1);
  P1.5 = 0;
  P1.4 = 1;
  x0001 = 0x46;
  x0000 = t2;
  x0000 = t2;
  x0001 = 0x42;
  P1.5 = 1;
}

/* 0C39D  copy the graphics buffer 14CC to the display  called from 0143 0378 03DF 0462 058B 05F8 0A4A 0A8E and 32 more */
void gfx_show()
{
  P1.4 = 1;
  P1.5 = 0;
  EA = 0;
  x0000_w = 0x0046;
  x0000_w = 0x104C;
  x0001 = 0x42;
  EA = 1;
  R2R1 = 0x0800;
  DPHDPL = 0x14CC;
  R0 = 0;
  while (1) {
    P1.5 = 1;
    P1.5 = 0;
    x[R0] = x[DPHDPL];
    t1 = R1 - 1 != 0;
    DPHDPL = DPHDPL + 1;
    R1 = R1 - 1;
    if (t1) continue;
    t2 = R2 - 1 != 0;
    R2 = R2 - 1;
    if (t2) continue;
  }
  P1.5 = 1;
}

/* 0C3CD  called from 24AB 24B8 25BD */
void spectrum_show()
{
  P1.4 = 1;
  P1.5 = 0;
  x0000_w = 0xC046;
  x0000_w = 0x1142;
  DPHDPL = 0x168C;
  R0 = 0;
  R2 = 4;
  while (1) {
    R1 = 0xFC;
    while (1) {
      P1.5 = 1;
      P1.5 = 0;
      x[R0] = x[DPHDPL];
      t1 = R1 - 1 != 0;
      DPHDPL = DPHDPL + 1;
      R1 = R1 - 1;
      if (t1) continue;
    }
    t2 = R2 - 1 != 0;
    R2 = R2 - 1;
    if (t2) continue;
  }
  P1.5 = 1;
}

/* 0C3FC  called from 1EED 206F 2200 24B5 2587 */
void spectrum_frame()
{
  P1.4 = 1;
  P1.5 = 1;
  DPHDPL = 0x168C;
  R2 = 0x3F;
  while (1) {
    x[DPHDPL]_l = 0x80000000;
    x[DPHDPL + 4]_l = 0;
    x[DPHDPL + 8]_l = 0;
    x[DPHDPL + 0x000C]_l = 1;
    t1 = R2 - 1 != 0;
    DPHDPL = DPHDPL + 0x0010;
    R2 = R2 - 1;
    if (t1) continue;
  }
}

/* 0C42C  called from 56D1 */
void survey_frame()
{
  P1.4 = 1;
  P1.5 = 1;
  R2R1 = 0x1010;
  DPHDPL = 0x16CC;
  while (1) {
    x[DPHDPL] = 0;
    t1 = R2 - 1 != 0;
    DPHDPL = DPHDPL + 1;
    R2 = R2 - 1;
    if (t1) continue;
    t2 = R1 - 1 != 0;
    R2R1 = R1 - 1 + 0x1000;
    if (t2) continue;
  }
  R2R1 = 0x0E41;
  DPHDPL = 0x18AC;
  while (1) {
    x[DPHDPL] = 0x80;
    DPHDPL = DPHDPL + 1;
    while (1) {
      x[DPHDPL] = 0;
      t3 = R2 - 1 != 0;
      DPHDPL = DPHDPL + 1;
      R2 = R2 - 1;
      if (t3) continue;
    }
    x[DPHDPL] = 1;
    t4 = R1 - 1 != 0;
    R2R1 = R1 - 1 + 0x0E00;
    DPHDPL = DPHDPL + 1;
    if (t4) continue;
  }
  DPHDPL = 0x1F3A;
  A = x1F3A + 1;
  if (x1F3A + 1 == 9) {
    A = 1;
  }
  x[DPHDPL] = A;
  DPHDPL = 0x18AC;
  R0 = A;
  while (1) {
    t5 = R0 - 1 != 0;
    DPHDPL = DPL + {DPH,0x10};
    R0 = R0 - 1;
    if (t5) continue;
  }
  R2R1 = 0x0804;
  while (1) {
    x[DPL + {DPH,4}] = 0x80;
    t6 = R1 - 1 != 0;
    DPHDPL = DPL + {DPH,4};
    R1 = R1 - 1;
    if (t6) continue;
    t7 = R2 - 1 != 0;
    DPHDPL = DPL + {DPH,0x70};
    R1 = 4;
    R2 = R2 - 1;
    if (t7) continue;
  }
  DPHDPL = 0x18CC;
  A = 0xFF;
  R2 = 0x10;
  while (1) {
    x[DPHDPL] = A;
    t8 = R2 - 1 != 0;
    DPHDPL = DPHDPL + 1;
    R2 = R2 - 1;
    if (t8) continue;
  }
  DPHDPL = 0x1CBC;
  A = 0xFF;
  R2 = 0x10;
  while (1) {
    x[DPHDPL] = A;
    t9 = R2 - 1 != 0;
    DPHDPL = DPHDPL + 1;
    R2 = R2 - 1;
    if (t9) continue;
  }
  x18B0 = 0x80;
  x18B4 = 0x80;
  x18B8 = 0x80;
  x18C0 = 0x80;
  x18C4 = 0x80;
  x18C8 = 0x80;
}

/* 0C4D0  called from 2934 2A03 2B91 2D1A 2D3C */
R7 counts_to_y(R6R7)
{
  R5 = y_scale;
  if (y_scale != 0) {
    while (1) {
      t1 = R5 - 1 != 0;
      R5 = R5 - 1;
      R7 = LO(R6R7 >> 1);
      R6 = R6 >> 1;
      if (t1) continue;
    }
  }
  if (0x5A >= R7) {
    if (R6 == 0) {
      t2 = 0x5A - R7 >= 0x1C;
      R7 = 0x5A - R7;
      if (t2) goto LC4F0;
    }
  }
  R7 = 0x1C;
LC4F0:
  return R7;
}

/* 0C4F1  256 channels to 128 columns and the vertical scale  called from 2208 258F 27D8 */
void spectrum_fold(R7)
{
  R2R1 = 0;
  R0 = 0x80;
  if (R7 != 0) {
    if (R7 == 1) goto LC544;
    if (R7 == 2) goto LC54A;
    if (R7 == 3) goto LC550;
  }
  DPHDPL = 5;
  while (1) {
    t1 = {x[DPHDPL] >> 1,LO(x[DPHDPL + 2]_w >> 1)} + {x[DPHDPL + 2] >> 1,LO(x[DPHDPL]_w >> 1)};
    x[DPH1DPL1] = HI({x[DPHDPL] >> 1,LO(x[DPHDPL + 2]_w >> 1)} + {x[DPHDPL + 2] >> 1,LO(x[DPHDPL]_w >> 1)});
    x[DPH1DPL1 + 1] = LO(t1);
    DPHDPL = DPHDPL + 4;
    if ((R1R2 < t1)) {
      R1 = HI(t1);
      R2 = LO(t1);
    }
    t2 = R0 - 1 != 0;
    R0 = R0 - 1;
    if (t2) continue;
  }
  goto LC57B;
LC544:
  DPHDPL = 5;
  goto LC556;
LC54A:
  DPHDPL = 0x0085;
  goto LC556;
LC550:
  DPHDPL = 0x0105;
LC556:
  R0 = 0x80;
  while (1) {
    t3 = x[DPHDPL];
    x[DPH1DPL1] = x[DPHDPL];
    t4 = x[DPHDPL + 1];
    x[DPH1DPL1 + 1] = x[DPHDPL + 1];
    DPHDPL = DPHDPL + 2;
    if ((R1R2 < {t3,t4})) {
      R1 = t3;
      R2 = t4;
    }
    t5 = R0 - 1 != 0;
    R0 = R0 - 1;
    if (t5) continue;
  }
LC57B:
  if (24.1) {
    R3 = 0;
    while (1) {
      if (R1 == 0) break;
      R2 = LO(R1R2 >> 1);
      R1 = R1 >> 1;
      R3 = R3 + 1;
    }
    while (1) {
      if ((R2 & 0xC0) == 0) break;
      R2 = R2 >> 1;
      R3 = R3 + 1;
    }
    y_scale = R3;
  }
}

/* 0C59B  called from 1BEA */
void end_time()
{
  x14BF = x210C;
  R4 = LO(x210E / 0x10 * 0x000A) + x210E % 0x10;
  R5 = LO(x210D / 0x10 * 0x000A) + x210D % 0x10;
  R6 = xFE08 + 1;
  R7 = xFE09;
  while (1) {
    t1 = R5 + 1 != 0x3C;
    R5 = R5 + 1;
    if (!t1) {
      t2 = R4 + 1 != 0x18;
      R4 = R4 + 1;
      R5 = 0;
      if (!t2) {
        R4 = 0;
      }
    }
    t3 = R7 - 1 != 0;
    R7 = R7 - 1;
    if (t3) continue;
    t4 = R6 - 1 != 0;
    R6 = R6 - 1;
    if (t4) continue;
  }
  x1CD2 = swap(R5 / 0x0A) + R5 % 0x0A;
  x14CB = swap(R4 / 0x0A) + R4 % 0x0A;
}

/* 0C5FD  called from 9038 9052 907A 90A2 */
R7 bcd_to_bin(R7)
{
  return LO(R7 / 0x10 * 0x000A) + R7 % 0x10;
}

/* 0F933  called from FF37 */
R2R4 sub_F933(R4R5, R3R2R1, R6, R0, A, C)
{
  while (1) {
    R7 = A;
    if (!slave_first_done) {
      if (slave_first_done) goto LFF26;
      if (slave_first_done) goto LFF29;
      if (slave_first_done) goto LFF2C;
      if (slave_first_done) goto LFF2F;
      if (slave_first_done) goto LFF32;
      A = A | d58;
      if (!C) goto LFF62;
      seconds = seconds & (A | R7);
      if (slave_first_done) goto LFF40;
      A = (A | R7 | R6 | R1) & battery;
      if (25.0) goto LFF86;
    }
    C = carry(A, R1);
    A = A + R1;
    if (!28.5) {
      A = A & d[R0] | R1;
LFF29:
      if (28.2) goto LFF7E;
LFF2C:
      if (slave_first_done) goto LFF51;
      A = A | R6 | R7;
      if (slave_first_done) goto LFF54;
      while (1) {
        latch0_copy = latch0_copy & (A | d[R1]);
        sub_F933(R4R5, R3R2R1, R6, A | d[R1]);
        if (slave_first_done) {
          if (slave_first_done) goto LFF5F;
          if (slave_first_done) break;
          if (!26.0) goto LFF76;
          if (!26.7) goto LFF76;
          return /*RETI*/;
LFF51:
          sub_F935(R4R5, R3R2R1, R6, A | R6 | R7);
          return;
LFF54:
          sub_F935(R4R5, R3R2R1, R6, A);
          if (!26.2) goto LFF79;
          if (slave_first_done) goto LFF7C;
        }
        if (slave_first_done) goto LFF7F;
LFF5F:
        if (25.5) goto LFFA7;
LFF62:
        if (!25.5) goto LFF92;
        A = HI({(((A | d31) + R5 + R5 | d32) + R5 + R5 ^ d30) + R5,((A | d31) + R5 + R5 | d32) + R5 + R5 ^ d30} + R3R5);
        C = (d[R1] < 9);
        if (d[R1] != 9) continue;
      }
      A = A | R1;
    }
  }
LFF79:
  A = d[R0] + R3 + CY(C) + R3 + CY(carry(d[R0], R3));
LFF7C:
LFF7E:
  R4 = R4 + 1;
LFF7F:
  d48 = d48 | A;
  t1 = d[R0];
  d[R0] = A + R4;
  t2 = d4C;
  d4C = t1;
  A = t2;
LFF86:
  if (R6 == 0x44) {
    return /*RETI*/;
  }
  A = A ^ R3;
LFF92:
LFFA7:
  P1.4 = 0;
  P1.5 = 0;
  x[R0] = 0xD5;
  P1.4 = 1;
  P1.5 = 1;
  sub_10004();
}

/* 0F935  called from FF51 FF54 */
R2R4 sub_F935(R4R5, R3R2R1, R6, R0, A, C)
{
  while (1) {
    R7 = A;
    if (!slave_first_done) {
      if (slave_first_done) goto LFF26;
      if (slave_first_done) goto LFF29;
      if (slave_first_done) goto LFF2C;
      if (slave_first_done) goto LFF2F;
      if (slave_first_done) goto LFF32;
      A = A | d58;
      if (!C) goto LFF62;
      seconds = seconds & (A | R7);
      if (slave_first_done) goto LFF40;
      A = (A | R7 | R6 | R1) & battery;
      if (25.0) goto LFF86;
    }
    C = carry(A, R1);
    A = A + R1;
    if (!28.5) {
      A = A & d[R0] | R1;
LFF29:
      if (28.2) goto LFF7E;
LFF2C:
      if (slave_first_done) goto LFF51;
      A = A | R6 | R7;
      if (slave_first_done) goto LFF54;
      while (1) {
        latch0_copy = latch0_copy & (A | d[R1]);
        sub_F933(R4R5, R3R2R1, R6, A | d[R1]);
        if (slave_first_done) {
          if (slave_first_done) goto LFF5F;
          if (slave_first_done) break;
          if (!26.0) goto LFF76;
          if (!26.7) goto LFF76;
          return /*RETI*/;
LFF51:
          sub_F935(R4R5, R3R2R1, R6, A | R6 | R7);
          return;
LFF54:
          sub_F935(R4R5, R3R2R1, R6, A);
          if (!26.2) goto LFF79;
          if (slave_first_done) goto LFF7C;
        }
        if (slave_first_done) goto LFF7F;
LFF5F:
        if (25.5) goto LFFA7;
LFF62:
        if (!25.5) goto LFF92;
        A = HI({(((A | d31) + R5 + R5 | d32) + R5 + R5 ^ d30) + R5,((A | d31) + R5 + R5 | d32) + R5 + R5 ^ d30} + R3R5);
        C = (d[R1] < 9);
        if (d[R1] != 9) continue;
      }
      A = A | R1;
    }
  }
LFF79:
  A = d[R0] + R3 + CY(C) + R3 + CY(carry(d[R0], R3));
LFF7C:
LFF7E:
  R4 = R4 + 1;
LFF7F:
  d48 = d48 | A;
  t1 = d[R0];
  d[R0] = A + R4;
  t2 = d4C;
  d4C = t1;
  A = t2;
LFF86:
  if (R6 == 0x44) {
    return /*RETI*/;
  }
  A = A ^ R3;
LFF92:
LFFA7:
  P1.4 = 0;
  P1.5 = 0;
  x[R0] = 0xD5;
  P1.4 = 1;
  P1.5 = 1;
  sub_10004();
}

/* 0FF16 */
void sub_FF16(R4R5R6R7, R3R2R1, R0, A)
{
  while (1) {
    R7 = A;
    if (!slave_first_done) {
      if (slave_first_done) goto LFF26;
      if (slave_first_done) goto LFF29;
      if (slave_first_done) goto LFF2C;
      if (slave_first_done) goto LFF2F;
      if (slave_first_done) goto LFF32;
      A = A | d58;
      if (!C) goto LFF62;
      seconds = seconds & (A | R7);
      if (slave_first_done) goto LFF40;
      A = (A | R7 | R6 | R1) & battery;
      if (25.0) goto LFF86;
    }
    C = carry(A, R1);
    A = A + R1;
    if (!28.5) {
      A = A & d[R0] | R1;
LFF29:
      if (28.2) goto LFF7E;
LFF2C:
      if (slave_first_done) goto LFF51;
      A = A | R6 | R7;
      if (slave_first_done) goto LFF54;
      while (1) {
        latch0_copy = latch0_copy & (A | d[R1]);
        sub_F933(R4R5, R3R2R1, R6, A | d[R1]);
        if (slave_first_done) {
          if (slave_first_done) goto LFF5F;
          if (slave_first_done) break;
          if (!26.0) goto LFF76;
          if (!26.7) goto LFF76;
          return /*RETI*/;
LFF51:
          sub_F935(R4R5, R3R2R1, R6, A | R6 | R7);
          return;
LFF54:
          sub_F935(R4R5, R3R2R1, R6, A);
          if (!26.2) goto LFF79;
          if (slave_first_done) goto LFF7C;
        }
        if (slave_first_done) goto LFF7F;
LFF5F:
        if (25.5) goto LFFA7;
LFF62:
        if (!25.5) goto LFF92;
        A = HI({(((A | d31) + R5 + R5 | d32) + R5 + R5 ^ d30) + R5,((A | d31) + R5 + R5 | d32) + R5 + R5 ^ d30} + R3R5);
        C = (d[R1] < 9);
        if (d[R1] != 9) continue;
      }
      A = A | R1;
    }
  }
LFF79:
  A = d[R0] + R3 + CY(C) + R3 + CY(carry(d[R0], R3));
LFF7C:
LFF7E:
  R4 = R4 + 1;
LFF7F:
  d48 = d48 | A;
  t1 = d[R0];
  d[R0] = A + R4;
  t2 = d4C;
  d4C = t1;
  A = t2;
LFF86:
  if (R6 == 0x44) {
    return /*RETI*/;
  }
  A = A ^ R3;
LFF92:
LFFA7:
  P1.4 = 0;
  P1.5 = 0;
  x[R0] = 0xD5;
  P1.4 = 1;
  P1.5 = 1;
  sub_10004();
}

/* 10004 */
void sub_10004()
{
  while (1) {
    return;
    A = 0;
    R0 = 0x7F;
    while (1) {
      d[R0] = A;
      t1 = R0 - 1 != 0;
      R0 = R0 - 1;
      if (t1) continue;
    }
    SP = 0x3B;
  }
}

/* 100D5  the highest peak, for the stabilisation */
void cs_peak_find()
{
  i = 2;
  while (1) {
    if (i >= 0xFD) break;
    x[0x0605 + {HI(i * 4),LO(i * 4)}]_l = float(x[i * 2 + 5]_w);
    i++;
  }
  x1543_p = &x0205;
  smooth(&x0605);
  x1543_l = 0x020A0505;
  x1547_w = 0x174F;
  derivative(&x0205);
  x1543_l = 0x020E0505;
  x1547_w = 0x17DB;
  derivative(&x0205);
  x13F1_l = 0;
  i = 0x14;
  while (1) {
    if (i >= 0xFA) break;
    if (x[0x0205 + {HI(i * 4),LO(i * 4)}]_l != x13F1_l) {
      if (x[0x0205 + {HI(i * 4),LO(i * 4)}]_l >= x13F1_l /*float*/) {
        x13F1_l = x[0x0205 + {HI(i * 4),LO(i * 4)}]_l;
        d2B_w = i;
      }
    }
    i++;
  }
  peak_measure(d2B_w);
}

/* 101D6  seven or more point filter from the table at 1:190F  called from 1014E 10171 111C3 111E6 */
void derivative(R3R2R1)
{
  x1540 = R3;
  x1541 = R2;
  x1542 = R1;
  x14AE = 0;
  while (1) {
    if (x14AE >= 3) break;
    *(x1543_p + {HI(x14AE * 4),LO(x14AE * 4)})_l = 0;
    x14AE++;
  }
  x14AE = 3;
  while (1) {
    if (x14AE >= 0xF8) {
      break;
    }
    *(x1543_p + {HI(x14AE * 4),LO(x14AE * 4)})_l = 0;
    A = x14AE;
    R0 = p_range + 1;
    goto L10252;
    while (1) {
      A = A >> 1;
L10252:
      t1 = R0 - 1 != 0;
      R0 = R0 - 1;
      if (t1) continue;
    }
    x14B1 = c[0x18AD + A] * 2 + 5;
    x14AF_w = c[0x18AD + A];
    while (1) {
      if (x14AF >= x14B1) {
        break;
      }
      t2 = {*[x1543_p + {HI(x14AE * 4),LO(x14AE * 4)}],*[x1543_p + {HI(x14AE * 4),LO(x14AE * 4)} + 1]_p};
      sub_11E43(x1546_p, {HI(x14B0 * 0x001C),LO(x14B0 * 0x001C)} + x14AF * 2);
      A = x14AF + (x14AE - 2 - x14B0);
      R0 = 2;
      R6 = HI(x14AF + (x14AE - 2 - x14B0));
      while (1) {
        t3 = R0 - 1 != 0;
        R0 = R0 - 1;
        R6 = HI(R6A * 2);
        A = A * 2;
        if (t3) continue;
      }
      *({POP(),POP(),POP()})_l = pushed +. pushed *. {*[x1540_p + R6A],*[x1540_p + R6A + 1]_p};
      x14AF++;
    }
    t4 = {*[x1543_p + {HI(x14AE * 4),LO(x14AE * 4)}],*[x1543_p + {HI(x14AE * 4),LO(x14AE * 4)} + 1]_p};
    sub_11E43(x1546_p, {HI(x14B0 * 0x001C),LO(x14B0 * 0x001C)} + x14B1 * 2);
    *(x1543_p + {HI(x14AE * 4),LO(x14AE * 4)})_l = t4 /. float(BA);
    x14AE++;
  }
}

/* 103B0  called from 1012B 111A0 */
void smooth(R3R2R1)
{
  x1540 = R3;
  x1541 = R2;
  x1542 = R1;
  x14AE = 2;
  while (1) {
    if (x14AE >= 0xFA) {
      break;
    }
    if ((x14AE < 7)) {
      *(x1543_p + {HI(x14AE * 4),LO(x14AE * 4)})_l = {*[x1540_p + {HI(x14AE * 4),LO(x14AE * 4)}],*[x1540_p + {HI(x14AE * 4),LO(x14AE * 4)} + 1]_p};
    } else {
      A = x14AE;
      R0 = p_range + 1;
      goto L10423;
      while (1) {
        A = A >> 1;
L10423:
        t1 = R0 - 1 != 0;
        R0 = R0 - 1;
        if (t1) continue;
      }
      *(x1543_p + {HI(x14AE * 4),LO(x14AE * 4)})_l = float(c[0x1867 + LO(c[0x18AD + A] * 0x000E)]_w) *. {*[x1540_p + {HI(x14AE * 4),LO(x14AE * 4)}],*[x1540_p + {HI(x14AE * 4),LO(x14AE * 4)} + 1]_p};
      x14AF_w = c[0x18AD + A] + 0x0100;
      while (1) {
        if ((x14B0 + 1 < x14AF)) {
          break;
        }
        A = x14AE + x14AF;
        R0 = 2;
        R6 = rlc(0, carry(x14AE, x14AF));
        while (1) {
          t2 = R0 - 1 != 0;
          R0 = R0 - 1;
          R6 = HI(R6A * 2);
          A = A * 2;
          if (t2) continue;
        }
        R2R1 = x1541_w;
        A = x14AE - x14AF;
        R0 = 2;
        R3 = x1540;
        R6 = HI(x14AE - x14AF);
        while (1) {
          t3 = R0 - 1 != 0;
          R0 = R0 - 1;
          R6 = HI(R6A * 2);
          A = A * 2;
          if (t3) continue;
        }
        *({POP(),POP(),POP()})_l = pushed +. (pushed +. {*[{R3,R2R1 + R6A}],*[{R3,R2R1 + R6A} + 1]_p}) *. float(c[x14AF * 2 + (LO(x14B0 * 0x000E) + 0x1867)]_w);
        x14AF++;
      }
      *(x1543_p + {HI(x14AE * 4),LO(x14AE * 4)})_l = {*[x1543_p + {HI(x14AE * 4),LO(x14AE * 4)}],*[x1543_p + {HI(x14AE * 4),LO(x14AE * 4)} + 1]_p} /. 10000f;
    }
    x14AE++;
  }
}

/* 105A3  called from 1084F 11266 */
R4R5R6R7 channel_to_energy_b1(R4R5R6R7)
{
  x1542_l = R4R5R6R7;
  if (p_range == 0) {
    x1542_l = x1542_l /. 2f;
  }
  x14AA_l = p_e0_l;
  x14AA_l = x14AA_l +. x1542_l *. p_e1_l;
  x14AA_l = x14AA_l +. x1542_l *. p_e2_l *. x1542_l;
  if ((x14AA_l < 0 /*float*/)) {
    x14AA_l = 0;
  }
  return x14AA_l;
}

/* 10650  centre, width and limits of one peak; 1 = rejected  called from 101D2 11246 */
R7 peak_measure(R6R7)
{
  x1540 = R6;
  x1541 = R7;
  i = x1541 - 3;
  while (1) {
    if ((x1540_w + 2 < i)) {
      break;
    }
    if (x[0x0A05 + {HI(i * 4),LO(i * 4)}]_l >= 0 /*float*/) {
      if (0 == x[0x0A05 + {HI(i * 4),LO(i * 4)}]_l) {
        if (x[0x0A09 + {HI(i * 4),LO(i * 4)}]_l == {0 - x[0x0A05 + {HI(i * 4),LO(i * 4)}]_l,0 - x[0x0A05 + {HI(i * 4),LO(i * 4)}]_l,0 - x[0x0A05 + {HI(i * 4),LO(i * 4)}]_l,0 - x[0x0A05 + {HI(i * 4),LO(i * 4)}]_l}) goto L1071B;
        if ((x[0x0A09 + {HI(i * 4),LO(i * 4)}]_l < {0 - x[0x0A05 + {HI(i * 4),LO(i * 4)}]_l,0 - x[0x0A05 + {HI(i * 4),LO(i * 4)}]_l,0 - x[0x0A05 + {HI(i * 4),LO(i * 4)}]_l,0 - x[0x0A05 + {HI(i * 4),LO(i * 4)}]_l} /*float*/)) goto L1071B;
      } else {
        if ((x[0x0A09 + {HI(i * 4),LO(i * 4)}]_l *. x[{HI(i * 4),5} + (LO(i * 4) + 0x0A00)]_l < 0 /*float*/)) {
L1071B:
          if (x[0x0A01 + {HI(i * 4),LO(i * 4)}]_l != 0) {
            if (x[0x0A01 + {HI(i * 4),LO(i * 4)}]_l >= 0 /*float*/) {
              if ((x[0x0A0D + {HI(i * 4),LO(i * 4)}]_l < 0 /*float*/)) break;
            }
          }
        }
      }
    }
    i++;
  }
  if ((x1540_w + 2 < i)) {
    return 1;
  }
  x1540_w = i;
  this_ch_l = float(i);
  if (x[{HI(i * 4),5} + (LO(i * 4) + 0x0A00)]_l == x[0x0A09 + {HI(i * 4),LO(i * 4)}]_l) {
    return 1;
  }
  this_ch_l = this_ch_l +. x[0x0A05 + {HI(i * 4),LO(i * 4)}]_l /. (x[0x0A05 + {HI(i * 4),LO(i * 4)}]_l -. x[{HI(i * 4),9} + (LO(i * 4) + 0x0A00)]_l);
  if ((this_ch_l < 2f /*float*/)) {
    if (this_ch_l != 253f) {
      if (this_ch_l >= 253f /*float*/) {
        return 1;
      }
    }
  }
  t1 = channel_to_energy_b1(this_ch_l);
  x1471_l = t1;
  x1471_l = x[&res_const + p_range * 4]_l /. sqrt(x1471_l) *. x1471_l;
  A = 6;
  R0 = p_range + 1;
  R6 = 0;
  goto L108A9;
  while (1) {
    R6 = HI(R6A * 2);
    A = A * 2;
L108A9:
    t2 = R0 - 1 != 0;
    R0 = R0 - 1;
    if (t2) continue;
  }
  x1471_l = pushed /. float(R6A);
  x1471_l = x1471_l *. 0.015f;
  x1471_l = x1471_l +. 0.5f;
  x1475 = LO(int(x1471_l));
  if ((0x00FC < x1540_w + LO(int(x1471_l)))) {
    return 1;
  }
  i = x1541 + 2;
  while (1) {
    if ((x1540_w + x1475 < i)) break;
    if (x[0x0A05 + {HI(i * 4),LO(i * 4)}]_l != 0) {
      if (x[0x0A05 + {HI(i * 4),LO(i * 4)}]_l >= 0 /*float*/) break;
    }
    i++;
  }
  x13F6 = i;
  x1476_l = x[0x0205 + {HI(x13F6 * 4),LO(x13F6 * 4)}]_l;
  if (x1475 >= x1540_w) {
    return 1;
  }
  i = x1541 - 2;
  while (1) {
    if ((i < x1540_w - x1475)) break;
    if ((x[0x0A05 + {HI(i * 4),LO(i * 4)}]_l < 0 /*float*/)) break;
    i--;
  }
  x13F5 = i;
  x147A_l = x[0x0205 + {HI(x13F5 * 4),LO(x13F5 * 4)}]_l;
  if (x13F5 == x13F6) {
    return 1;
  }
  x141D_l = (x1476_l -. x147A_l) /. float(x13F6 - x13F5);
  x1419_l = x147A_l -. float(x13F5) *. x141D_l;
  A = x1541;
  R0 = 2;
  R6 = x1540;
  while (1) {
    t3 = R0 - 1 != 0;
    R0 = R0 - 1;
    R6 = HI(R6A * 2);
    A = A * 2;
    if (t3) continue;
  }
  x147E_l = x[0x0A05 + R6A]_l *. -1f;
  A = x1541;
  R0 = 2;
  R6 = x1540;
  while (1) {
    t4 = R0 - 1 != 0;
    R0 = R0 - 1;
    R6 = HI(R6A * 2);
    A = A * 2;
    if (t4) continue;
  }
  if ((x[0x0E05 + R6A] | x[0x0E06 + R6A] | x[0x0E07 + R6A] | x[0x0E08 + R6A]) == 0) {
    return 1;
  }
  A = x1541;
  R0 = 2;
  R6 = x1540;
  while (1) {
    t5 = R0 - 1 != 0;
    R0 = R0 - 1;
    R6 = HI(R6A * 2);
    A = A * 2;
    if (t5) continue;
  }
  x147E_l = pushed /. x[0x0E05 + R6A]_l;
  A = x1541;
  R0 = 2;
  R6 = x1540;
  while (1) {
    t6 = R0 - 1 != 0;
    R0 = R0 - 1;
    R6 = HI(R6A * 2);
    A = A * 2;
    if (t6) continue;
  }
  A = x1541;
  R0 = 2;
  R6 = x1540;
  while (1) {
    t7 = R0 - 1 != 0;
    R0 = R0 - 1;
    R6 = HI(R6A * 2);
    A = A * 2;
    if (t7) continue;
  }
  A = x1541;
  R0 = 2;
  R6 = x1540;
  while (1) {
    t8 = R0 - 1 != 0;
    R0 = R0 - 1;
    R6 = HI(R6A * 2);
    A = A * 2;
    if (t8) continue;
  }
  x1486_l = pushed +. x[0x0205 + R6A]_l;
  A = x1541;
  R0 = 2;
  R6 = x1540;
  while (1) {
    t9 = R0 - 1 != 0;
    R0 = R0 - 1;
    R6 = HI(R6A * 2);
    A = A * 2;
    if (t9) continue;
  }
  x1482_l = x[0x0A09 + R6A]_l *. -1f;
  A = x1541;
  R0 = 2;
  R6 = x1540;
  while (1) {
    t10 = R0 - 1 != 0;
    R0 = R0 - 1;
    R6 = HI(R6A * 2);
    A = A * 2;
    if (t10) continue;
  }
  if ((x[0x0E09 + R6A] | x[0x0E0A + R6A] | x[0x0E0B + R6A] | x[0x0E0C + R6A]) == 0) {
    return 1;
  }
  A = x1541;
  R0 = 2;
  R6 = x1540;
  while (1) {
    t11 = R0 - 1 != 0;
    R0 = R0 - 1;
    R6 = HI(R6A * 2);
    A = A * 2;
    if (t11) continue;
  }
  x1482_l = pushed /. x[0x0E09 + R6A]_l;
  A = x1541;
  R0 = 2;
  R6 = x1540;
  while (1) {
    t12 = R0 - 1 != 0;
    R0 = R0 - 1;
    R6 = HI(R6A * 2);
    A = A * 2;
    if (t12) continue;
  }
  x148A_l = x[0x0209 + R6A]_l;
  A = x1541;
  R0 = 2;
  R6 = x1540;
  while (1) {
    t13 = R0 - 1 != 0;
    R0 = R0 - 1;
    R6 = HI(R6A * 2);
    A = A * 2;
    if (t13) continue;
  }
  x148A_l = pushed +. (pushed +. x[0x0A09 + R6A]_l) *. x1482_l;
  t14 = fabs_b1(x147E_l);
  t15 = fabs_b1(x1482_l);
  if ((t15 < t14 /*float*/)) {
    x1415_l = 1f +. this_ch_l;
    x1411_l = x148A_l -. x1419_l -. x1415_l *. x141D_l;
  } else {
    x1415_l = this_ch_l;
    x1411_l = x1486_l -. x1419_l -. x1415_l *. x141D_l;
  }
  i = x1541 - 1;
  while (1) {
    if ((i < x13F5)) {
      break;
    }
    x148E_l = float(i) *. x141D_l +. x1419_l +. x1411_l /. 2f;
    if (x[0x0205 + {HI(i * 4),LO(i * 4)}]_l != x148E_l) {
      if (x[0x0205 + {HI(i * 4),LO(i * 4)}]_l >= x148E_l /*float*/) goto L10DB6;
    }
    x13F7 = i + 1;
    x1492_l = x[0x0205 + {HI((i + 1) * 4),LO((i + 1) * 4)}]_l;
    break;
L10DB6:
    i--;
  }
  i = x1541 + 1;
  while (1) {
    if ((x13F6 < i)) {
      break;
    }
    x148E_l = float(i) *. x141D_l +. x1419_l +. x1411_l /. 2f;
    if (x[0x0205 + {HI(i * 4),LO(i * 4)}]_l != x148E_l) {
      if (x[0x0205 + {HI(i * 4),LO(i * 4)}]_l >= x148E_l /*float*/) goto L10E51;
    }
    x13F8 = i - 1;
    x1496_l = x[0x0205 + {HI((i - 1) * 4),LO((i - 1) * 4)}]_l;
    break;
L10E51:
    i++;
  }
  i = x13F7;
  x149A_l = x1492_l -. (float(i) *. x141D_l +. x1419_l +. x1411_l /. 2f);
  x13E9_l = x1492_l -. x[0x0201 + {HI(x13F7 * 4),LO(x13F7 * 4)}]_l -. x141D_l;
  if ((x13E9 | x13EA | x13EB | x13EC) == 0) {
    return 1;
  }
  x149A_l = x149A_l /. x13E9_l;
  i = x13F8;
  x149E_l = x1496_l -. (float(i) *. x141D_l +. x1419_l +. x1411_l /. 2f);
  x13E9_l = x1496_l -. x[0x0209 + {HI(x13F8 * 4),LO(x13F8 * 4)}]_l +. x141D_l;
  if ((x13E9 | x13EA | x13EB | x13EC) == 0) {
    return 1;
  }
  x149E_l = x149E_l /. x13E9_l;
  x13F9_l = float(x13F8 - x13F7) +. x149A_l +. x149E_l;
  A = x1541;
  R0 = p_range + 1;
  R6 = x1540;
  goto L10FEE;
  while (1) {
    A = LO(R6A >> 1);
    R6 = R6 >> 1;
L10FEE:
    t16 = R0 - 1 != 0;
    R0 = R0 - 1;
    if (t16) continue;
  }
  this_fwhm_l = c[c[0x18AD + R6A] * 0x000C + 0x0010]_l *. x13F9_l *. x13F9_l;
  A = x1541;
  R0 = p_range + 1;
  R6 = x1540;
  goto L11048;
  while (1) {
    A = LO(R6A >> 1);
    R6 = R6 >> 1;
L11048:
    t17 = R0 - 1 != 0;
    R0 = R0 - 1;
    if (t17) continue;
  }
  this_fwhm_l = pushed +. c[c[0x18AD + R6A] * 0x000C + 0x0014]_l *. x13F9_l;
  A = x1541;
  R0 = p_range + 1;
  R6 = x1540;
  goto L11099;
  while (1) {
    A = LO(R6A >> 1);
    R6 = R6 >> 1;
L11099:
    t18 = R0 - 1 != 0;
    R0 = R0 - 1;
    if (t18) continue;
  }
  this_fwhm_l = pushed +. c[c[0x18AD + R6A] * 0x000C + 0x0018]_l;
  this_fwhm_l = this_fwhm_l /. this_ch_l;
  this_fwhm_l = this_fwhm_l *. 100f;
  if (this_fwhm_l != 0) {
    if (this_fwhm_l >= 0 /*float*/) goto L1110C;
  }
  return 1;
L1110C:
  return 0;
}

/* 1110F */
void peak_search()
{
  peak_count_w = 0;
  x0605_l = 0;
  x0609_l = 0;
  x09F9_l = 0;
  x09FD_l = 0;
  x0A01_l = 0;
  i = 2;
  while (1) {
    if (i >= 0xFD) break;
    x[0x0605 + {HI(i * 4),LO(i * 4)}]_l = float(x[i * 2 + 5]_w);
    i++;
  }
  x1543_p = &x0205;
  smooth(&x0605);
  x1543_l = 0x020A0505;
  x1547_w = 0x174F;
  derivative(&x0205);
  x1543_l = 0x020E0505;
  x1547_w = 0x17DB;
  derivative(&x0205);
  d28 = 4;
  while (1) {
    d28++;
    if (d28 >= 0xF8) {
      break;
    }
    if (x[0x0A01 + {HI(d28 * 4),LO(d28 * 4)}]_l == 0) continue;
    if ((x[0x0A01 + {HI(d28 * 4),LO(d28 * 4)}]_l < 0 /*float*/)) continue;
    if (x[0x0A09 + {HI(d28 * 4),LO(d28 * 4)}]_l != 0) {
      if (x[0x0A09 + {HI(d28 * 4),LO(d28 * 4)}]_l >= 0 /*float*/) continue;
    }
    t1 = peak_measure(d28);
    if (t1 != 0) continue;
    x[&peak_ch + peak_count * 4]_l = this_ch_l;
    t2 = channel_to_energy_b1(this_ch_l);
    x[&peak_energy + peak_count * 4]_l = t2;
    if (x[&peak_energy + peak_count * 4]_l != 0) {
      if (x[&peak_energy + peak_count * 4]_l >= 0 /*float*/) goto L112A4;
    }
    continue;
L112A4:
    x13D5_l = x[&res_const + p_range * 4]_l;
    x13D5_l = x13D5_l /. sqrt(x[&peak_energy + peak_count * 4]_l);
    x13E1_l = x13D5_l -. this_fwhm_l;
    x13E1_l = x13E1_l /. x13D5_l;
    if ((x[&peak_energy + peak_count * 4]_l < 144f /*float*/)) {
      x13E1_l = 0;
    }
    if ((x[&peak_energy + peak_count * 4]_l < 90f /*float*/)) {
      x13E1_l = 0;
    }
    t3 = fabs_b1(x13E1_l);
    x13E1_l = t3;
    if ((x[&peak_energy + peak_count * 4]_l < 300f /*float*/)) {
      x13F1_l = 0.35f;
    } else {
      x13F1_l = 0.25f;
    }
    if (x13E1_l >= x13F1_l /*float*/) {
      continue;
    }
    if (peak_count >= 0x14) {
      continue;
    }
    x[&peak_fwhm + peak_count * 4]_l = this_fwhm_l;
    x[&peak_area + peak_count * 4]_l = 0;
    x[&peak_gross + peak_count * 4]_l = 0;
    j = x13F5;
    while (1) {
      if ((x13F6 < j)) {
        break;
      }
      x[0x0605 + {HI(j * 4),LO(j * 4)}]_l = float(x[j * 2 + 5]_w);
      x140D_l = float(j) *. x141D_l +. x1419_l;
      x[0x0605 + {HI(j * 4),LO(j * 4)}]_l = x[0x0605 + {HI(j * 4),LO(j * 4)}]_l -. x140D_l;
      if (x[0x0605 + {HI(j * 4),LO(j * 4)}]_l != 0) {
        if (x[0x0605 + {HI(j * 4),LO(j * 4)}]_l >= 0 /*float*/) {
          x[&peak_area + peak_count * 4]_l = x[&peak_area + peak_count * 4]_l +. x[0x0605 + {HI(j * 4),LO(j * 4)}]_l;
        }
      }
      x[&peak_gross + peak_count * 4]_l = x[&peak_gross + peak_count * 4]_l +. float(x[j * 2 + 5]_w);
      j++;
    }
    x[&peak_error + peak_count * 4]_l = sqrt(x[&peak_gross + peak_count * 4]_l *. 2f +. x[&peak_area + peak_count * 4]_l);
    if (0 != x[&peak_area + peak_count * 4]_l) {
      x[&peak_error + peak_count * 4]_l = x[&peak_error + peak_count * 4]_l /. x[&peak_area + peak_count * 4]_l;
    } else {
      x[&peak_error + peak_count * 4]_l = 0;
    }
    if (x[&peak_error + peak_count * 4]_l != 0) {
      if (x[&peak_error + peak_count * 4]_l >= 0 /*float*/) goto L1165D;
    }
    x[&peak_error + peak_count * 4]_l = 99999f;
L1165D:
    if ((x[&peak_error + peak_count * 4]_l < 0.2f /*float*/)) {
      x[&peak_from + peak_count] = x13F5;
      x[&peak_to + peak_count] = x13F6;
      x[&peak_used + peak_count] = 0;
      peak_count++;
    }
    d28 += 3;
  }
}

/* 1FE00 */
void sub_1FE00()
{
  peak_search();
}

/* 1FE03 */
void sub_1FE03()
{
  cs_peak_find();
}
