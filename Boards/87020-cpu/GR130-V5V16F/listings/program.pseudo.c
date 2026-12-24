/* made by Tools/m8051lift.py, see there for the notation */

/* 00000  reset vector: self test, checks of the memory, then the first menu */
void main(R0)
{
  P1.4 = 0;
  P1.5 = 0;
  x[R0] = 0xD5;
  P1.4 = 1;
  P1.5 = 1;
  goto L1B5B;
  while (1) {
    hw_init();
    version_w = 0;
    serial_no_w = 0;
    x3E7D_l = 0x051AFE02;
    x3E81_l = 0x1F65021F;
    x3E85 = 0x51;
    sscanf(c:tab_cal_id);
    tick_word_w = 0;
    batt_on = 0;
    lcd_clear_text();
    gfx_clear();
    gfx_pos(1, 1);
    gfx_bitmap(DPH1DPL1, c:cB234);
    gfx_pos(3, 6);
    gfx_bitmap(DPH1DPL1, c:cB2FA);
    gfx_show();
    text_pos(0, 0x0C);
    print(" Version        ");
    text_pos(8, 0x0C);
    sprintf(&text_buf, "%2u.%02uF", version_w / 0x0064, version_w - version_w / 0x0064 * 0x0064);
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
      if (x[&magic + i] != c[&tab_magic + i]) {
        j = 1;
      }
      i++;
    }
    if (stored_version == version) {
      if (stored_version[1] == version[1]) {
        A = stored_serial ^ serial_no;
        if (stored_serial == serial_no) {
          A = stored_serial[1] ^ serial_no[1];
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
        R2R1 = c[tab_setup_screens + 1 + LO(i * 3)]_w;
        A = ~(c[tab_setup_screens + 2 + LO(i * 3)]);
        R3 = c[&tab_setup_screens + LO(i * 3)];
        if (c[tab_setup_screens + 2 + LO(i * 3)] == 0xFF) {
          A = ~(R2);
        }
        if (A == 0) break;
        screen_p = R3;
        screen_p[1] = R2;
        screen_p[2] = R1;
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
    stab_ok = 0;
    auto_scale = 1;
    backlight_s = 0x3C;
    contrast_set(p_contrast, R5);
    dac_write(0x2113, gain);
    p_roi_from[3] = 2;
    p_roi_to[3] = 0xFE;
    xFE11 = 2;
    xFE19 = 0xFE;
    remote = 0;
    rx_commands = 0;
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
      R2R1 = c[tab_setup_screens + 1 + LO(i * 3)]_w;
      A = ~(c[tab_setup_screens + 2 + LO(i * 3)]);
      R3 = c[&tab_setup_screens + LO(i * 3)];
      if (c[tab_setup_screens + 2 + LO(i * 3)] == 0xFF) {
        A = ~(R2);
      }
      if (A == 0) break;
      screen_p = R3;
      screen_p[1] = R2;
      screen_p[2] = R1;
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
      if (next_state[2] == 2) goto L03B6;
    }
    menu_no = 0;
L03B6:
    seconds_w = last_seconds_w;
    batt_on = 1;
    IE1 = 0;
    EX1 = 1;
    goto_state(cC619_p);
    return;
L1B5B:
    A = 0;
    R0 = 0x7F;
    while (1) {
      d[R0] = A;
      t5 = R0 - 1 != 0;
      R0 = R0 - 1;
      if (!t5) break;
    }
    SP = 0x7E;
  }
}

/* 0000B */
void vec_timer0(R6R7, DPHDPL, R5, A, B)
{
  isr_tick(R6R7, DPHDPL, DPH1DPL1, R5, A);
}

/* 00013 */
void vec_int1()
{
  isr_key();
}

/* 0001B  not used */
void vec_timer1()
{
  return /*RETI*/;
}

/* 00023 */
void vec_serial0(DPHDPL, A)
{
  isr_serial0(DPHDPL, A);
}

/* 0002B  not used */
void vec_timer2()
{
  return /*RETI*/;
}

/* 00033  not used */
void vec_power_fail()
{
  return /*RETI*/;
}

/* 0003B  not used, the slave port is polled */
void vec_serial1()
{
  return /*RETI*/;
}

/* 00043  not used */
void vec_int2()
{
  return /*RETI*/;
}

/* 0004B  not used */
void vec_int3()
{
  return /*RETI*/;
}

/* 00053  not used */
void vec_int4()
{
  return /*RETI*/;
}

/* 0005B  not used */
void vec_int5()
{
  return /*RETI*/;
}

/* 00063 */
void vec_watchdog(A, C)
{
  isr_watchdog_beep(A);
}

/* 00080  R7: 0 peak search, 1 Cs peak for the stabilisation (bank 1)  called from 2D70 35F2 7632 */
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
    screen_p = c[&tab_menu_screens + LO(menu_no * 3)]_p;
    gfx_clear();
    lcd_clear_text();
    gfx_pos(0, 0);
    gfx_bitmap_ref(screen_p, DPH1DPL1);
    gfx_pos(0x0C, 0);
    t1 = gfx_bitmap(DPH1DPL1, c:cC1E6);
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
      if (i >= *[screen_p + 3]) break;
      n1_w = i;
      item_p = screen_p;
      item_p[1]_w = screen_p[1]_w + n1_w * 0x001D;
      px = *[{screen_p,screen_p[1]_w + n1_w * 0x001D + 5}];
      py = *[{screen_p,screen_p[1]_w + n1_w * 0x001D + 6}];
      text_pos(px, *[{screen_p,screen_p[1]_w + n1_w * 0x001D + 6}]);
      print(item_p + 8);
      i++;
    }
    R6 = *[screen_p];
    if ((*[screen_p + 3] - 1 < x[&menu_pos + *[screen_p]])) {
      x[&menu_pos + *[screen_p]] = 0;
    }
    i = x[&menu_pos + R6];
    n1_w = x[&menu_pos + R6];
    item_p = screen_p;
    item_p[1]_w = screen_p[1]_w + n1_w * 0x001D;
    px = *[{screen_p,screen_p[1]_w + n1_w * 0x001D + 5}];
    py = *[{screen_p,screen_p[1]_w + n1_w * 0x001D + 6}];
    t5 = HI(n1_w * 0x001D);
    gfx_pos(px - 1, py);
    gfx_row(6, DPH1DPL1, 3);
    j = 1;
    R6 = t5;
    while (1) {
      if ((*[item_p + 7] < j)) break;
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
        px = 0;
        py = *[item_p + 6];
        t7 = *[item_p + 6];
        gfx_pos(px, *[item_p + 6]);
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
            if ((i < *[screen_p + 3] - 1)) {
              i++;
            } else {
              i = 0;
              goto L09CA;
L0672:
              if (i != 0) {
                i--;
              } else {
                i = *[screen_p + 3] - 1;
                goto L09CA;
L0692:
                R2R1 = item_p[1]_w;
                R3 = item_p;
                if (*[item_p + 0x001D] != 0xFF) {
                  x[&menu_pos + *[{R3,R2R1 + 0x001E}]] = *[item_p + 0x001D];
                }
                if (*[{R3,R2R1 + 0x001F}] != 0xFF) {
                  x[&menu_pos + *[{R3,R2R1 + 0x0020}]] = *[{R3,R2R1 + 0x001F}];
                }
                if (*[{R3,R2R1 + 0x0019}] == 0x54) {
                  menu_no = *[{R3,R2R1 + 0x001B}];
                  if (*[{R3,R2R1 + 0x001A}] != 0xFF) {
                    x[&menu_pos + menu_no] = *[{R3,R2R1 + 0x001A}];
                  }
                  key = 0x51;
                  sprintf(&msg_buf, "*T%c%c", menu_no, x[&menu_pos + menu_no]);
                  t12 = remote_send4(&msg_buf);
                  R5 = BYTE2(t12);
                  R6 = BYTE1(t12);
                } else {
                  if (*[item_p + 0x0019] == 0x53) {
                    menu_no = *[item_p + 0x001B];
                    t13 = goto_state(cC61C_p);
                    R5 = BYTE2(t13);
                    R6 = BYTE1(t13);
                  }
                  if (*[item_p + 0x0019] == 0x45) {
                    t14 = goto_state(item_p + 0x0019);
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
                    rx_commands = 0;
                    sprintf(&msg_buf, "*H%c%c", 0, key);
                    remote_send4(&msg_buf);
                    alarm_ticks = 0x0A;
                    while (1) {
                      timer55 = 2;
                      wait_timer55(A);
                      alarm_ticks--;
                      checksum = 0;
                      if (rx_count >= 0x4A) break;
                      A = alarm_ticks;
                      if (alarm_ticks == 0) break;
                    }
                    if (alarm_ticks != 0) {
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
                    rx_commands = 1;
                    goto L09CA;
L08AE:
                    checksum = 0;
                    rx_commands = 0;
                    sprintf(&msg_buf, "*H%c%c", 0, key);
                    remote_send4(&msg_buf);
                    alarm_ticks = 5;
                    n1_w = 0;
                    while (1) {
                      if (rx_count != 0) {
                        t19 = com_get();
                        x[&library + n1_w] = t19;
                        checksum = checksum ^ x[&library + n1_w];
                        n1[1]++;
                        if (n1[1] == 0) {
                          n1++;
                        }
                        alarm_ticks = 5;
                      } else {
                        timer55 = 2;
                        wait_timer55(rx_count);
                        alarm_ticks--;
                      }
                      if (alarm_ticks == 0) break;
                    }
                    n2_w = n1_w;
                    while (1) {
                      if (n2_w >= n1_w + 0x001E /*signed*/) break;
                      x[&library + n2_w] = 0xFF;
                      n2[1]++;
                      if (n2[1] == 0) {
                        n2++;
                      }
                    }
                    rx_commands = 1;
                    sprintf(&msg_buf, "*K%c%c", 0, checksum);
                    t20 = remote_send4(&msg_buf);
                    R5 = BYTE2(t20);
                    R6 = BYTE1(t20);
                    goto L09CA;
L0993:
                    sprintf(&msg_buf, "*H%c%c", 0, key);
                    remote_send4(&msg_buf);
                    t21 = com_send(4, c:tab_cal_id);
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
            n1_w = i;
            item_p = screen_p;
            item_p[1]_w = screen_p[1]_w + n1_w * 0x001D;
            px = *[{screen_p,screen_p[1]_w + n1_w * 0x001D + 5}];
            py = *[{screen_p,screen_p[1]_w + n1_w * 0x001D + 6}];
            gfx_pos(px - 1, py);
            gfx_row(6, DPH1DPL1, 3);
            j = 1;
            while (1) {
              if ((*[item_p + 7] < j)) break;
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
  setup_again = 1;
  gfx_clear();
  lcd_clear_text();
  gfx_show();
  if (stored_view) {
    p_range = range_saved;
  }
  screen_p = c[&tab_setup_screens + LO(menu_no * 3)]_p;
  gfx_pos(0, 0);
  gfx_bitmap_ref(screen_p, DPH1DPL1);
  gfx_pos(0x0C, 0);
  t1 = gfx_bitmap(DPH1DPL1, c:cC1E6);
  battery_draw({R6,0x0C}, BYTE2(t1));
  setup_sync(screen_p, 0);
  setup_items2 = *[screen_p + 6];
  setup_items = *[screen_p + 6];
  i = 0;
  while (1) {
    if (i >= setup_items) break;
    x[&setup_visible + i] = 1;
    i++;
  }
  i = 0;
  while (1) {
    if (i >= setup_items) {
      break;
    }
    n1_w = i;
    item_p = screen_p;
    item_p[1]_w = screen_p[1]_w + n1_w * 0x0026;
    t2 = table_value(x[&setup_index + i] * 2, HI(screen_p[1]_w + n1_w * 0x0026 + 0x002A), screen_p[2] + n1[1] * 0x26 + 0x2A);
    j = t2;
    if (j != 0xFF) {
      t3 = table_value(x[&setup_index + i] * 2 + 1, HI(item_p[1]_w + 0x002A), item_p[2] + 0x2A);
      k = t3;
      if (t3 != 0) {
        if (t3 != 2) {
          if (t3 != 0x0A) {
            if (t3 == 1) {
              x[&setup_visible + j] = 1;
            }
          } else {
            x[&setup_visible + j] = 0;
            x[&setup_index + j] = 0;
          }
        } else {
          x[&setup_visible + (j & 0x0F)] = 0;
          x[&setup_visible + (swap(j & 0xF0) & 0x0F)] = 1;
        }
      } else {
        x[&setup_visible + j] = 0;
      }
    }
    i++;
  }
  i = 0;
  while (1) {
    if (i >= setup_items) break;
    if (x[&setup_visible + i] != 0) {
      setup_draw_item(screen_p, i);
    }
    i++;
  }
  i = 0;
  n1_w = i;
  item_p = screen_p;
  item_p[1]_w = screen_p[1]_w + n1_w * 0x0026;
  t4 = HI(n1_w * 0x0026);
  setup_mark(screen_p + n1_w * 0x0026);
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
    t7 = setup_unmark(item_p);
    gfx_show();
    R5 = BYTE2(t7);
    goto L0E24;
L0D39:
    if ((0 < x[&setup_index + i])) {
      x[&setup_index + i]--;
      R0 = A;
    } else {
      x[&setup_index + i] = *[item_p + 0x0023] - 1;
      R0 = A;
      goto L0E24;
L0D73:
      if ((x[&setup_index + i] < *[item_p + 0x0023] - 1)) {
        x[&setup_index + i] = x[&setup_index + i] + 1;
        R0 = A;
      } else {
        x[&setup_index + i] = 0;
        R0 = A;
        goto L0E24;
L0DA1:
        t8 = setup_items - 1;
        t9 = setup_next(i, setup_items - 1);
        i = LO(t9);
        R0 = A;
        R5 = t8;
        R6 = HI(t9);
        goto L0E24;
L0DB0:
        t10 = setup_items - 1;
        t11 = setup_prev(i, setup_items - 1);
        i = LO(t11);
        R0 = A;
        R5 = t10;
        R6 = HI(t11);
        goto L0E24;
L0DBF:
        if (*[screen_p + 3] == 0x54) {
          livetime_saved = p_ana_livetime;
          ana_time_saved_w = p_ana_time_w;
          range_saved = p_range;
          stored_view = 0;
          menu_no = *[screen_p + 5];
          x[&menu_pos + *[screen_p + 5]] = *[screen_p + 4];
          t12 = goto_state(cC619_p);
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
      if (key == 0x31) goto L0E6D;
    } else {
L0E6D:
      n1_w = i;
      item_p = screen_p;
      item_p[1]_w = screen_p[1]_w + n1_w * 0x0026;
      px = *[{screen_p,screen_p[1]_w + n1_w * 0x0026 + 0x001D}];
      py = *[{screen_p,screen_p[1]_w + n1_w * 0x0026 + 0x001E}];
      text_pos(px, *[{screen_p,screen_p[1]_w + n1_w * 0x0026 + 0x001E}]);
      n4 = *[item_p + 0x001F] + 1;
      t14 = table_ptr(LO(n4 * x[&setup_index + i]), HI(item_p[1]_w + 0x0024), item_p[2] + 0x24);
      print(t14);
      setup_store(screen_p, i);
      setup_item = i;
      while (1) {
        setup_again = 0;
        n1_w = i;
        item_p = screen_p;
        item_p[1]_w = screen_p[1]_w + n1_w * 0x0026;
        t15 = table_value(x[&setup_index + i] * 2, HI(screen_p[1]_w + n1_w * 0x0026 + 0x002A), screen_p[2] + n1[1] * 0x26 + 0x2A);
        j = t15;
        if (j != 0xFF) {
          setup_again = 1;
          t16 = table_value(x[&setup_index + i] * 2 + 1, HI(item_p[1]_w + 0x002A), item_p[2] + 0x2A);
          k = t16;
          x[&setup_visible + j] = k;
          if (k != 0) {
            if (k != 1) {
              if (k == 2) goto L0FDA;
              if (k == 0x3E) {
                goto L1050;
              }
              if (k != 0x0A) {
                goto L113E;
              }
              setup_clear_item(screen_p, j);
              x[&setup_index + j] = 0;
              goto L113E;
            }
            setup_draw_item(screen_p, j);
            setup_store(screen_p, j);
            goto L113E;
L0FDA:
            setup_clear_item(screen_p, j & 0x0F);
            x[&setup_visible + (j & 0x0F)] = 0;
            setup_draw_item(screen_p, swap(j & 0xF0) & 0x0F);
            x[&setup_visible + (swap(j & 0xF0) & 0x0F)] = 1;
            j = swap(j & 0xF0) & 0x0F;
            setup_store(screen_p, j);
            goto L113E;
          }
          setup_clear_item(screen_p, j);
          goto L113E;
L1050:
          setup_again = 0;
          if (p_ana_repeat != 0) {
            while (1) {
              n1_w = 1;
              x14C6 = screen_p;
              x14C7_w = screen_p[1]_w + n1_w * 0x0026;
              t17 = table_value(setup_index[1] * 2, HI(screen_p[1]_w + n1_w * 0x0026 + 0x0027), screen_p[2] + n1[1] * 0x26 + 0x27);
              n1_w = t17;
              n2_w = 6;
              x14C6 = screen_p;
              x14C7_w = screen_p[1]_w + n2_w * 0x0026;
              t18 = table_value(x2122 * 2, HI(screen_p[1]_w + n2_w * 0x0026 + 0x0027), screen_p[2] + n2[1] * 0x26 + 0x27);
              n2_w = t18;
              n2_w = t18 * 0x003C;
              if ((n1_w < n2_w /*signed*/)) break;
              if ((x2122 < *[x14C6_p + 0x0023] - 1)) {
                x2122++;
                continue;
              }
              x2122 = 0;
            }
            setup_draw_item(screen_p, 6);
            setup_store(screen_p, 6);
          }
L113E:
          i = j;
        }
        if (!setup_again) break;
      }
      i = setup_item;
      n1_w = i;
      item_p = screen_p;
      item_p[1]_w = screen_p[1]_w + n1_w * 0x0026;
      R5 = 0x26;
      R6 = HI(n1_w * 0x0026);
    }
    if (key != 0x32) {
      if (key != 0x33) {
        continue;
      }
    }
    n1_w = i;
    item_p = screen_p;
    item_p[1]_w = screen_p[1]_w + n1_w * 0x0026;
    t19 = HI(n1_w * 0x0026);
    t20 = setup_mark(screen_p + n1_w * 0x0026);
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
    n1_w = x3F2B;
    x[&setup_index + x3F2B] = 0;
    x3F28 = x3F24;
    x3F29_w = x3F25_w + n1_w * 0x0026;
    x3F2C = 0;
    while (1) {
      if (x3F2C >= *[x3F28_p + 0x0023]) {
        break;
      }
      if (*[x3F28_p + 0x0027] != 3) {
        if (*[x3F28_p + 0x0027] == 1) {
          t1 = table_ptr(0, HI(x3F29_w + 0x0020), x3F2A + 0x20);
          ptr1 = BYTE2(t1);
          ptr1[1] = BYTE1(t1);
          ptr1[2] = LO(t1);
          t2 = table_value(x3F2C, HI(x3F29_w + 0x0027), x3F2A + 0x27);
          A = *[ptr1_p] ^ LO(t2);
          if (*[ptr1_p] == LO(t2)) {
            A = HI(t2);
          }
          if (A == 0) {
            x[&setup_index + x3F2B] = x3F2C;
            x3F2C = 0xFE;
          }
        }
      } else {
        t3 = table_ptr(0, HI(x3F29_w + 0x0020), x3F2A + 0x20);
        ptr3 = BYTE2(t3);
        ptr3[1] = BYTE1(t3);
        ptr3[2] = LO(t3);
        t4 = table_value(x3F2C * 2, HI(x3F29_w + 0x0027), x3F2A + 0x27);
        A = *[ptr3_p + 1] ^ LO(t4);
        if (*[ptr3_p + 1] == LO(t4)) {
          A = HI(t4) ^ *[ptr3_p];
        }
        if (A == 0) {
          x[&setup_index + x3F2B] = x3F2C;
          x3F2C = 0xFE;
        }
      }
      x3F2C++;
    }
    if (x3F27 != 0) {
      x[&setup_index + x3F2B] = 0;
    }
    setup_store(x3F24_p, x3F2B);
    x3F2B++;
  }
  range_saved = p_range;
}

/* 01360  called from 0C83 11B2 */
R5 setup_mark(R3R2R1)
{
  filt_end[2] = R3;
  filt_end[3] = R2;
  x14B5 = R1;
  px = *[{R3,R2R1 + 0x001D}];
  py = *[{R3,R2R1 + 0x001E}];
  gfx_pos(px - 1, py);
  t1 = gfx_row(0x001E, DPH1DPL1, 3);
  x14B6 = 1;
  R5 = BYTE2(t1);
  while (1) {
    if ((*[filt_end[2]_p + 0x001F] < x14B6)) break;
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
  px = *[{R3,R2R1 + 0x001D}] - 1;
  py = *[{R3,R2R1 + 0x001E}];
  t1 = *[{R3,R2R1 + 0x001E}];
  gfx_pos(px, *[{R3,R2R1 + 0x001E}]);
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
    if (x[&setup_visible + R7] == 0) continue;
    if (x[&setup_visible + R7] != 0x0A) break;
  }
  return {R4,R5,x[&setup_visible + R7],R7};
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
    if (x[&setup_visible + R7] == 0) continue;
    if (x[&setup_visible + R7] != 0x0A) break;
  }
  return {R4,R5,x[&setup_visible + R7],R7};
}

/* 0143B  called from 0C50 0FC4 1010 112B */
void setup_draw_item(R3R2R1, R5)
{
  x14BB = R5;
  n1_w = x14BB;
  x14BC = R3;
  x14BD_w = R2R1 + n1_w * 0x0026;
  px = *[{R3,R2R1 + n1_w * 0x0026 + 9}];
  py = *[{R3,R2R1 + n1_w * 0x0026 + 0x000A}];
  text_pos(px, *[{R3,R2R1 + n1_w * 0x0026 + 0x000A}]);
  print(x14BC_p + 0x000C);
  px = *[x14BC_p + 0x001D];
  py = *[x14BC_p + 0x001E];
  text_pos(px, *[x14BC_p + 0x001E]);
  t1 = table_ptr(LO(x[&setup_index + x14BB] * (*[x14BC_p + 0x001F] + 1)), HI(x14BD_w + 0x0024), x14BE + 0x24);
  print(t1);
}

/* 014DD  called from 0FA4 0FEA 104A */
void setup_clear_item(R3R2R1, R5)
{
  px = 0;
  py = *[{R3,R2R1 + R5 * 0x0026 + 0x000A}];
  text_pos(px, *[{R3,R2R1 + R5 * 0x0026 + 0x000A}]);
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
    ptr1 = BYTE2(t1);
    ptr1[1] = BYTE1(t1);
    ptr1[2] = LO(t1);
    t2 = table_value(x[&setup_index + x3F2D], HI(x3F2F_w + 0x0027), x3F30 + 0x27);
    *(ptr1_p) = t2;
    return;
  }
  t3 = table_ptr(0, HI(x3F2F_w + 0x0020), x3F30 + 0x20);
  ptr3 = BYTE2(t3);
  ptr3[1] = BYTE1(t3);
  ptr3[2] = LO(t3);
  t4 = table_value(x[&setup_index + x3F2D] * 2, HI(x3F2F_w + 0x0027), x3F30 + 0x27);
  *(ptr3_p)_w = t4;
L15E0:
}

/* 015E1  called from 9B9E 9E10 */
R5R6 power_off_countdown()
{
  lcd_clear_text();
  gfx_clear();
  gfx_pos(1, 5);
  gfx_bitmap(DPH1DPL1, c:cC28B);
  gfx_show();
  com_off();
  remote = 0;
  n3_w = 3;
  while (1) {
    gfx_pos(7, 8);
    t1 = HI(n3_w * 0x0022);
    t2 = gfx_bitmap(DPH1DPL1, c:(&tab_digits + n3_w * 0x0022));
    gfx_show();
    R5 = BYTE2(t2);
    R6 = t1;
    if (n3_w != 0) {
      t3 = n3[1];
      n3[1]--;
      if (t3 == 0) {
        n3--;
      }
    }
    n2_w = 0;
L163A:
    if ((n2_w < 3 /*signed*/)) break;
  }
  if (n2_w == 1) {
    TR2 = 0;
  }
  n1_w = 0;
  while (1) {
    if (n1_w >= 0x9C40) break;
    if (P3.3) {
      EIE = 0;
      T2MOD = 0;
      key_flush();
      return R4R5R6R7;
    }
    n1[1]++;
    if (n1[1] == 0) {
      n1++;
    }
  }
  n2[1]++;
  if (n2[1] == 0) {
    n2++;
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
    x[&magic + i] = c[&tab_magic + i];
    i++;
  }
  p_roi_from_l = 0x64B2CC02;
  p_roi_to_l = 0x78C8E2FE;
  xFE0E_l = 0x32596602;
  xFE16_l = 0x3C6471FE;
  p_ana_time_w = 0x003C;
  menu_pos_w = 0x0500;
  state_msg[2] = 0;
  x1F4E_w = 2;
  cursor_ch = 1;
  segment = 1;
  gain = 0x80;
  gain_f_l = 67;
  gain_saved = 0x80;
  gain_f_saved_l = 67;
  rec_count_w = 0;
  rec_end_p = 0x000000;
  rec_read_p = 0x000000;
  x[&rec_table + 3 * 0]_p = 0x000000;
  this_fwhm_l = 0;
  stab_fwhm_l = 0;
  fwhm_ring_l = 0;
  x3E18_l = 0;
  x3E1C_l = 0;
  x3E20_l = 0;
  x3E24_l = 0;
  fwhm_n_w = 0;
  fwhm_pos_w = 0;
  this_ch_l = 0;
  stab_peak_l = this_ch_l;
  stab_fwhm_l = this_fwhm_l;
  p_contrast = 0x20;
  stab_counts_w = 0x0400;
  p_e2_l = tab_cal_e2_l;
  p_e1_l = tab_cal_e1_l;
  p_e0_l = tab_cal_e0_l;
  p_nai_dose_l = tab_cal_nai_l;
  p_gm_c0_l = tab_cal_gm_c0_l;
  p_gm_c1_l = tab_cal_gm_c1_l;
  p_gm_c2_l = tab_cal_gm_c2_l;
  p_gm_c3_l = tab_cal_gm_c3_l;
  res_const_l = 179.9f;
  res_const_3mev_l = 179.9f;
  n1_w = 0;
  while (1) {
    if (n1_w >= 0x0011 /*signed*/) break;
    x[&library + n1_w] = c[&tab_library + n1_w];
    n1[1]++;
    if (n1[1] == 0) {
      n1++;
    }
  }
  while (1) {
    if (c[&tab_library + n1_w] == 0xFF) break;
    i = 0;
    while (1) {
      if (i >= 0x14) break;
      x[&library + n1_w + i] = c[&tab_library + n1_w + i];
      i++;
    }
    t1 = carry(0x14, n1[1]);
    n1[1] += 0x14;
    n1 += CY(t1);
  }
  x[&library + n1_w] = 0xFF;
  x3E7D_l = 0x051AFE02;
  x3E81_l = 0x1F95021F;
  x3E85 = 0x8C;
  t2 = sscanf(c:tab_cal_id);
  unused_l = 0;
}

/* 01959 */
void state_default()
{
  lcd_clear_text();
  text_pos(0, 4);
  print(" DEFAULT LOADED ");
  text_pos(0, 6);
  print(c:cADFA);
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
    if (i == 3) break;
  }
  t2 = load_defaults();
  contrast_set(p_contrast, BYTE2(t2));
  dac_write(0x2113, gain);
  i = 0;
  while (1) {
    R2R1 = c[tab_setup_screens + 1 + LO(i * 3)]_w;
    A = ~(c[tab_setup_screens + 2 + LO(i * 3)]);
    R3 = c[&tab_setup_screens + LO(i * 3)];
    if (c[tab_setup_screens + 2 + LO(i * 3)] == 0xFF) {
      A = ~(R2);
    }
    if (A == 0) break;
    screen_p = R3;
    screen_p[1] = R2;
    screen_p[2] = R1;
    i++;
    setup_sync(R3R2R1, 1);
  }
  last_seconds_w = p_ana_time_w;
  ana_time_saved_w = p_ana_time_w;
  t3 = p_ana_time;
  lcd_clear_text();
  text_pos(0, 6);
  print(c:cAE7C);
  text_pos(0, 0x0E);
  print("LONG PRESS DOWN   TO CONTINUE   ");
  key_flush();
  wait_key({t3,0xB2}, 0x0E);
  next_state_p = 0x540500;
  goto_state(&next_state);
}

/* 01ABE  wait for a button; sleeps (PCON stop) after the backlight time  called from 046A 0591 0C93 1D7F 28AA 3DA9 7254 7DC6 and 3 more */
R5R6 idle(R6, R5, R0)
{
  t1 = latch1_bit4(1);
  R7 = t1;
  while (1) {
    if (key_count != 0) break;
    if (backlight_s == 0) break;
  }
  if (key_count == 0) {
    if (!key_scan) {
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
        rx_commands = 1;
      }
    }
  }
  return R4R5R6R7;
}

/* 01B67 */
void state_analysis()
{
  stored_view = 0;
  t1 = clock_seconds();
  time_now_l = t1;
  R6 = BYTE1(t1);
  if (p_ana_repeat != 0) {
    while (1) {
      key = 0;
      clock_on = 1;
      batt_on = 1;
      analysis_measure(R6);
      clock_on = 0;
      batt_on = 0;
      time_now_l = stab_time_l;
      if (key == 0xB2) {
        goto L1CF6;
      }
      if (slave_err != 0) {
        goto L1CF6;
      }
      if ((rec_addr_w < 0xFDE7)) {
        if (p_ana_repeat == 1) {
          spectrum_store();
        }
      } else {
        text_pos(2, 7);
        print("MEMORY FULL!");
        beep(0x54);
      }
      if (p_ana_repeat == 2) {
        spectrum_send();
      }
      lcd_clear_text();
      gfx_clear();
      gfx_show();
      end_time();
      repeat_now = 0;
      text_pos(0, 5);
      print("  WAIT FOR NEXT ");
      text_pos(0, 7);
      print("    START AT    ");
      while (1) {
        TR0 = 0;
        while (1) {
          rtc_control = 0xC0;
          rx_get[2] = rtc_sec;
          rtc_control = 0;
          R7 = rtc_sec;
          if (rtc_sec != last_sec2) break;
          if (key_count != 0) break;
        }
        TH0 = 0x3C;
        TL0 = 0xB5;
        tick20 = 5;
        TR0 = 1;
        rtc_control = 0xC0;
        sprintf(&msg_buf, "%02bX:%02bX:%02bX", rtc_hour, rtc_min, R7);
        last_sec2 = rtc_sec;
        rtc_control = 0;
        text_pos(4, 0x0C);
        print(&msg_buf);
        t2 = sprintf(&text_buf, "%02bX:%02bX:%02bX", next_hour, next_min, next_sec);
        text_pos(4, 0x0A);
        print(&text_buf);
        t3 = memcmp(2, 2);
        R6 = HI(t2);
        if (t3 == 0) {
          repeat_now = 1;
        }
        if (repeat_now) break;
        if (key_count != 0) break;
      }
      if (key_count != 0) break;
    }
    lcd_clear_text();
    key_flush();
L1CF6:
    goto_state(&next_state);
    return;
  }
  goto_address(c:analysis_measure);
}

/* 01D0A  called from 1E13 5FC1 */
R7 stab_timeout_check()
{
  key = 0xB2;
  if (time_now_l - stab_time_l != 14400) {
    if (time_now_l - stab_time_l >= 14400) goto L1D34;
  }
  goto L1DC1;
L1D34:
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
    if (key == 0x33) break;
  }
  lcd_clear_text();
L1DC1:
  return key;
}

/* 01DC4  called from 1B82 */
void analysis_measure(R6)
{
  R7 = p_ana_zoom;
  if (p_ana_zoom != 0) {
    if ((cursor_ch < 0x40)) {
      segment = 1;
      R6 = cursor_ch;
    } else {
      segment = (LO({swap(cursor_ch + 0xC0),rrc(swap(cursor_ch + 0xC0), carry(cursor_ch, 0xC0))} >> 1) & 3) + 1;
      R6 = cursor_ch + 0xC0;
    }
  }
  segment = LO(segment * R7);
  peak_count_w = 0;
  overflow = 0;
  peak_col = 0;
  overflow_ch = 0;
  screen_title(c:cB3C4, R6);
  spectrum_box(DPHDPL);
  gfx_show();
  t1 = stab_timeout_check();
  if (t1 != 0xB2) {
    next_state_p = 0x540000;
    menu_pos = 1;
    if (p_ana_repeat != 0) {
      SP--;
      SP--;
    }
    goto_state(&next_state);
  }
  dac_write(0x2113, gain);
  p_range = range_saved;
  range_set(range_saved);
  slave_reset();
  text_pos(0x0C, 2);
  print("MEAS");
  A = spec_count;
  if (spec_count == 0) {
    A = spec_count[1];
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
    if (p_ana_repeat != 0) {
      goto L2319;
    }
    state_msg[1] = x1F4F;
    goto_state(&next_state);
  }
  clock_read();
  auto_scale = 1;
  clock_on = 1;
  second_flag = 0;
  first_block = 1;
  slave_first_done = 0;
  slave_started = 0;
  ana_running = 1;
  while (1) {
    if (!slave_started) continue;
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
        last_seconds_w = seconds_w;
        if (p_ana_repeat != 0) {
          goto L2319;
        }
        state_msg[1] = x1F4F;
        t7 = goto_state(&next_state);
        R6 = HI(t7);
        goto L206D;
      }
      if (first_block) {
        first_block = 0;
        top_count_w = 0;
        dead_time_w = 0x03E8;
        dead_sum_l = 0;
        pulses_base_l = pulses_total_l;
        pulses_block_l = 0;
        R6 = pulses_total[2];
      } else {
        t8 = analysis_accumulate();
        R6 = HI(t8);
      }
L206D:
      if (overflow) {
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
        t9 = seconds_lo;
        seconds_lo--;
        R5 = 2;
        if (t9 == 0) {
          seconds--;
        }
        if (p_ana_repeat != 0) {
          break;
        }
        wait_key({R6,0xB2}, R5);
        break;
      }
      A = dead_time;
      if (dead_time == 0) {
        A = dead_time[1];
      }
      if (A != 0) {
        dead_ms_l = dead_time_w;
        if (p_ana_livetime != 0) {
          f4_l = (1000f -. float({dead_ms,dead_ms[1],dead_time,dead_time[1]})) /. 10f;
        } else {
          f4_l = (float(dead_ms_l) +. -1000f) *. 100f;
          f4_l = f4_l /. float(dead_ms_l);
        }
        f4_l = f4_l +. 0.5f;
        if ((f4_l < 0 /*float*/)) {
          f4_l = 0;
        }
        sprintf(&text_buf, "%3.0f", f4_l);
        text_pos(3, 0x0C);
        print(&text_buf);
        print("%");
      }
      text_pos(2, 0x0F);
      sprintf(&text_buf, "%5u", seconds_w);
      print(&text_buf);
      spectrum_frame();
      spectrum_fold(segment);
      cursor_place();
      cursor_draw();
      roi_sums();
      draw_info_lines();
      text_pos(0, 0x0D);
      sprintf(&text_buf, "CA%5bu CC%6u", cursor_ch, x[cursor_ch * 2 + 5]_w);
      print(&text_buf);
      spectrum_plot();
      text_pos(0x0D, 0x0C);
      print(c:(LO(y_scale * 4) + 0xD300 + {HI(y_scale * 4),0x76}));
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
        last_seconds_w = seconds_w;
        if (p_ana_repeat != 0) {
          key = 0xB2;
          return;
        }
        clock_on = 0;
        state_msg[1] = x1F4F;
        goto_state(&next_state);
      }
      second_flag = 0;
    }
    if (seconds_lo == p_ana_time[1]) {
      if (seconds == p_ana_time) {
        analysis_accumulate();
      }
    }
    last_seconds_w = seconds_w;
    slave_cmd(0x53);
    clock_on = 0;
    if (p_ana_repeat != 0) break;
    state_msg[1] = x1F4F;
    goto_state(&next_state);
  }
L2319:
}

/* 0231A  called from 206A 22EB */
R6 analysis_accumulate()
{
  n3_w = 2;
  while (1) {
    if (n3 >= 1) {
      break;
    }
    if ((x[&slave_spectrum + n3_w * 2]_w + x[n3_w * 2 + 5]_w < x[&slave_spectrum + n3_w * 2]_w)) {
      if (p_range == 0) {
        R6 = x[&slave_spectrum + n3_w * 2];
        if (8 >= n3_w) goto L23C8;
        if (n3_w >= 0x000E) goto L23C8;
        if (overflow_ch != 0) goto L23C8;
        overflow_ch = n3[1];
        n3_w = 0x00FF;
      } else {
        R6 = x[&slave_spectrum + n3_w * 2];
        if ((4 < n3_w)) {
          if (n3_w >= 7) goto L23C8;
          if (overflow_ch != 0) goto L23C8;
          overflow_ch = n3[1];
          n3_w = 0x00FF;
        } else {
L23C8:
          if (overflow_ch == 0) {
            overflow = 1;
            return;
          }
        }
      }
    }
    n3[1]++;
    if (n3[1] == 0) {
      n3++;
    }
  }
  n3_w = 2;
  while (1) {
    if (n3 >= 1) break;
    x[n3_w * 2 + 5]_w = x[n3_w * 2 + 5]_w + {x[0x2212 + n3_w * 2],x[&slave_spectrum + n3_w * 2]};
    if ((top_count_w < x[n3_w * 2 + 5]_w)) {
      top_count_w = x[n3_w * 2 + 5]_w;
      top_ch_w = n3_w;
    }
    n3[1]++;
    if (n3[1] == 0) {
      n3++;
    }
  }
  dead_sum_l += dead_time_w;
  pulses_block_l = pulses_total_l - pulses_base_l;
}

/* 02473  called from 2283 28AD */
R5R6R7 analysis_keys()
{
  key = 0;
  if (key_count != 0) {
    t1 = key_get();
    key = t1;
    if (t1 != 0x11) {
      if (t1 == 0x12) goto L24A6;
      if (t1 == 0x13) goto L24A6;
      if (t1 == 0x30) goto L24BC;
      if (t1 == 0x31) goto L24B3;
      if (t1 == 0x32) goto L24CE;
      if (t1 == 0x33) goto L24C6;
      if (t1 != 0x10) goto L24D7;
    }
    cursor_erase();
    spectrum_show();
    goto L24D7;
L24A6:
    auto_scale = 0;
    cursor_erase();
    spectrum_frame();
    spectrum_show();
    goto L24D7;
L24B3:
    cursor_ch += key_step;
    goto L24D7;
L24BC:
    cursor_ch = cursor_ch - key_step;
    goto L24D7;
L24C6:
    if (y_scale != 0) {
      y_scale--;
      goto L24D7;
L24CE:
      if ((y_scale < 0x0A)) {
        y_scale++;
      }
    }
L24D7:
    if (key != 0x31) {
      if (key == 0x30) goto L24E6;
    } else {
L24E6:
      if (p_ana_zoom != 0) {
        if (cursor_ch != 0) {
          while (1) {
            if (cursor_ch == 0xFF) {
              segment = 3;
              break;
            }
            if (cursor_ch == 1) {
              segment = 1;
              break;
            }
            R7 = cursor_ch;
            if ((cursor_ch < c[&tab_segment_from + segment])) {
              if (segment == 1) {
                segment = 3;
              } else {
                segment--;
              }
            }
            if ((c[&tab_segment_to + segment] < R7)) {
              if (segment == 3) {
                segment = 1;
              } else {
                segment++;
              }
            }
            if ((R7 < c[&tab_segment_from + segment])) continue;
            if (c[&tab_segment_to + segment] >= R7) break;
          }
        }
      }
      if (segment != segment_prev) {
        spectrum_frame();
        spectrum_fold(segment);
        text_pos(0x0D, 0x0C);
        print(c:(LO(y_scale * 4) + 0xD300 + {HI(y_scale * 4),0x76}));
        cursor_place();
        cursor_draw();
        spectrum_plot();
      } else {
        cursor_place();
        cursor_draw();
        spectrum_show();
      }
      segment_prev = segment;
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
      if (key != 0x33) goto L265C;
    }
    cursor_place();
    cursor_draw();
    spectrum_plot();
L265C:
    sprintf(&msg_buf, "*C%c%c", 0, key);
    t3 = remote_send4(&msg_buf);
    R5 = BYTE2(t3);
    R6 = BYTE1(t3);
  }
  return {R4,R5,R6,key};
}

/* 02686 */
void state_see_spectrum(R6)
{
  screen_title(c:cB3C4, R6);
  R7 = p_ana_zoom;
  if (p_ana_zoom != 0) {
    if ((cursor_ch < 0x40)) {
      segment = 1;
    } else {
      segment = (LO({swap(cursor_ch + 0xC0),rrc(swap(cursor_ch + 0xC0), carry(cursor_ch, 0xC0))} >> 1) & 3) + 1;
    }
  }
  segment = LO(segment * R7);
  spectrum_box(0x21F3);
  gfx_show();
  text_pos(0x0C, 2);
  print("STOP");
  A = spec_count;
  if (spec_count == 0) {
    A = spec_count[1];
  }
  if (A != 0) {
    text_pos(7, 2);
    if (stored_view) {
      sprintf(&text_buf, "%4u", view_no_w);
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
  if (!stored_view) {
    seconds_w = last_seconds_w;
  }
  text_pos(0, 0x0F);
  time_text();
  print(&text_buf);
  roi_sums();
  spectrum_fold(segment);
  cursor_place();
  cursor_draw();
  text_pos(0, 0x0D);
  sprintf(&text_buf, "CA%5bu CC%6u", cursor_ch, x[cursor_ch * 2 + 5]_w);
  print(&text_buf);
  spectrum_plot();
  t2 = draw_info_lines();
  text_pos(0x0D, 0x0C);
  print(c:(LO(y_scale * 4) + 0xD300 + {HI(y_scale * 4),0x76}));
  clock_on = 1;
  n3_w = 2;
  R5 = 0x0C;
  R6 = HI(t2);
  while (1) {
    if (n3 >= 1) break;
    A = ~(x[n3_w * 2 + 6]);
    R6 = x[n3_w * 2 + 5];
    if (x[n3_w * 2 + 6] == 0xFF) {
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
    n3[1]++;
    if (n3[1] == 0) {
      n3++;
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
      if (key != 0x33) goto L28D8;
    }
    text_pos(0x0D, 0x0C);
    print(c:(LO(y_scale * 4) + 0xD300 + {HI(y_scale * 4),0x76}));
    R5 = 0x0C;
L28D8:
    if (key == 0xB2) break;
  }
  clock_on = 0;
  goto_state(&next_state);
}

/* 028EA  screen column and height of the channel cursor  called from 220C 25A2 25AD 2653 27D1 */
void cursor_place()
{
  cursor_x = cursor_ch / (2 - p_ana_zoom);
  if (segment != 0) {
    cursor_x = cursor_x - LO((segment - 1) * 0x0040);
  }
  t1 = counts_to_y(x[&view_buf + cursor_x * 2]_w);
  cursor_y = t1;
}

/* 02933  called from 249E 24A8 */
void cursor_erase()
{
  if (cursor_x != 0) {
    if (cursor_x != 0x7F) {
      py = cursor_y - 3;
      while (1) {
        if (cursor_y - 10 >= py) break;
        if ((py < 0x1C /*signed*/)) break;
        pixel_clear(0x38D1, cursor_x, py);
        py--;
      }
    }
  }
}

/* 0296B  called from 220F 25A5 25B0 2656 27D4 */
void cursor_draw()
{
  py = cursor_y - 3;
  while (1) {
    if (cursor_y - 10 >= py) break;
    if ((py < 0x1C /*signed*/)) break;
    pixel_set(0x38D1, cursor_x, py);
    py--;
  }
}

/* 02998  called from 1E0D 26BE */
void spectrum_box(DPHDPL)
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

/* 029D1  called from 2263 25A8 2659 2822 */
void spectrum_plot()
{
  k_p = 0x5AFF00;
  while (1) {
    if (i >= 0x7F) {
      break;
    }
    y_prev = k;
    t1 = i * 2 + 0x2480;
    t2 = counts_to_y(x[&view_buf + i * 2]_w);
    k = t2;
    if ((y_prev < k)) {
      n4 = y_prev;
      DPHDPL = t1;
      while (1) {
        if ((k < n4)) break;
        pixel_set(DPHDPL, j, n4);
        n4++;
      }
      j++;
      pixel_set(DPHDPL, j, k);
    } else {
      if ((k < y_prev)) {
        j++;
        pixel_set(t1, j, y_prev);
        n4 = y_prev;
        while (1) {
          if ((n4 < k)) goto L2A57;
          pixel_set(DPHDPL, j, n4);
          n4--;
        }
      }
      if (k == y_prev) {
        j++;
        pixel_set(t1, j, k);
      }
    }
L2A57:
    i++;
  }
  if (!ana_running) {
    if (peak_count == 0) {
      roi_fill();
    } else {
      peaks_fill();
    }
  }
  gfx_pos(5, 2);
  if (segment != 2) {
    if (segment == 3) goto L2AA3;
    if (segment != 1) goto L2AB3;
    ptr1_p = c:cC343;
  } else {
    ptr1_p = c:cC35D;
    goto L2AC1;
L2AA3:
    ptr1_p = c:cC377;
    goto L2AC1;
L2AB3:
    ptr1_p = c:cC391;
  }
L2AC1:
  gfx_bitmap(DPH1DPL1, ptr1[1], ptr1[2]);
  gfx_show();
}

/* 02AD3  hatch the three regions under the curve  called from 2A65 */
void roi_fill()
{
  i = c[&tab_segment_from + segment];
  while (1) {
    if (i >= c[&tab_segment_to + segment]) {
      break;
    }
    px = 0;
    while (1) {
      if (px >= 3 /*signed*/) {
        break;
      }
      if ((x[p_range * 4 + 0xFE0A + {rlc(px, px < 3 /*signed*/) - rlc(px, px < 3 /*signed*/) - CY((px & 0x80)),px}] - 1 < i)) {
        if (x[p_range * 4 + 0xFE12 + {rlc(px, px < 3 /*signed*/) - rlc(px, px < 3 /*signed*/) - CY((px & 0x80)),px}] >= i) {
          k = i / (2 - p_ana_zoom);
          if (segment != 0) {
            k = k - LO((segment - 1) * 0x0040);
          } else {
            i++;
          }
          t1 = k * 2 + 0x2480;
          t2 = counts_to_y(x[&view_buf + k * 2]_w);
          j = t2;
          py = t2;
          DPHDPL = t1;
          while (1) {
            if ((0x5A < py /*signed*/)) break;
            pixel_set(DPHDPL, k, py);
            py++;
          }
        }
      }
      px++;
    }
    i++;
  }
}

/* 02BAD  hatch the found peaks above their background line  called from 2A6A */
void peaks_fill()
{
  i = 0;
  while (1) {
    if (i >= peak_count) {
      break;
    }
    if (x[&peak_from + i] >= c[&tab_segment_from + segment]) {
      if (c[&tab_segment_to + segment] >= x[&peak_to + i]) {
        k = x[&peak_from + i] / (2 - p_ana_zoom);
        R1 = x[&peak_to + i];
        R6 = 2 - p_ana_zoom;
        if (segment != 0) {
          k = k - LO((segment - 1) * 0x0040);
        }
        j = R1 / R6;
        if (segment != 0) {
          j = j - LO((segment - 1) * 0x0040);
        }
        line_y1_l = float(x[&view_buf + k * 2]_w);
        line_y2_l = float(x[&view_buf + j * 2]_w);
        line_dx_l = float(j - k);
        line_slope_l = line_y2_l -. line_y1_l;
        line_slope_l = line_slope_l /. line_dx_l;
        line_offset_l = line_y1_l;
        line_offset_l = line_offset_l -. float(k) *. line_slope_l;
        px = k;
        while (1) {
          if ((j < px)) break;
          line_y_l = float(px) *. line_slope_l +. line_offset_l;
          t1 = counts_to_y({BYTE1(int(line_y_l)),LO(int(line_y_l))});
          py = t1;
          while (1) {
            t2 = {rlc(px, C) - rlc(px, C) - CY((px & 0x80)),px} * 2 + 0x2480;
            t3 = counts_to_y(x[&view_buf + {rlc(px, C) - rlc(px, C) - CY((px & 0x80)),px} * 2]_w);
            if ((py < t3)) break;
            pixel_set(t2, px, py);
            py--;
          }
          px++;
        }
      }
    }
    i++;
  }
}

/* 02D50 */
void state_nuclide_ident(R6)
{
  nuclide_count = 0;
  screen_title(c:cBC24, R6);
  text_pos(2, 8);
  print("COMPUTING ...");
  far_call(0);
  lcd_clear_text();
  if (peak_count != 0) {
    n1_w = 0x0011;
    n4 = 0;
    while (1) {
      if (x[&library + n1_w] == 0xFF) {
        break;
      }
      n3_w = 0;
      must_have_ok = 1;
      k_w = 0;
      while (1) {
        if (j >= 5) {
          break;
        }
        if (x[0xE002 + {HI(j * 2),LO(j * 2)} + n1_w]_w == 0) {
          break;
        }
        if ((x[0xE002 + {HI(j * 2),LO(j * 2)} + n1_w] < 0 /*signed*/)) {
          line_sign = 0xFF;
          must_have_ok = 0;
          R4R5 = x[0xE002 + {HI(j * 2),LO(j * 2)} + n1_w]_w;
          C = (x[0xE002 + {HI(j * 2),LO(j * 2)} + n1_w] < 0 /*signed*/);
        } else {
          line_sign = 1;
          R4R5 = x[0xE002 + {HI(j * 2),LO(j * 2)} + n1_w]_w;
          C = (x[0xE002 + {HI(j * 2),LO(j * 2)} + n1_w] < 0 /*signed*/);
        }
        energy_window({rlc(line_sign, C) - rlc(line_sign, C) - CY((line_sign & 0x80)),line_sign} * R4R5);
        i = 0;
        while (1) {
          if (i >= peak_count) {
            break;
          }
          if (x[&peak_used + i] == 0) {
            x[&match_list + k] = 0;
            if (x[&peak_energy + i * 4]_l >= float(win_low_w) /*float*/) {
              if (x[&peak_energy + i * 4]_l != float(win_high_w)) {
                if (x[&peak_energy + i * 4]_l >= float(win_high_w) /*float*/) goto L2EBD;
              }
              if (line_sign == 0xFF) {
                must_have_ok = 1;
              }
              x[&match_list + k] = i;
              k++;
              if (j >= x[0xE001 + n1_w]) break;
              n3[1]++;
              if (n3[1] == 0) {
                n3++;
              }
              break;
            }
          }
L2EBD:
          i++;
        }
        j++;
      }
      if (n3_w >= x[&library + n1_w]) {
        if (must_have_ok != 0) {
          x[&nuclide_area + nuclide_count * 4]_l = 0;
          i = 0;
          while (1) {
            if (i >= k) break;
            x[&peak_used + x[&match_list + i]] = 1;
            x[&nuclide_area + nuclide_count * 4]_l = x[&nuclide_area + nuclide_count * 4]_l +. x[&peak_area + x[&match_list + i] * 4]_l;
            i++;
          }
          x[&nuclide_order + nuclide_count] = nuclide_count;
          t1 = nuclide_count;
          nuclide_count++;
          x[&nuclide_rec + t1 * 2]_w = n1_w;
        }
      }
      t2 = carry(0x14, n1[1]);
      n1[1] += 0x14;
      n1 += CY(t2);
    }
  }
  x[&nuclide_area + nuclide_count * 4]_l = 0;
  i = 0;
  while (1) {
    if (i >= peak_count) break;
    if (x[&peak_used + i] == 0) {
      x[&nuclide_area + nuclide_count * 4]_l = x[&nuclide_area + nuclide_count * 4]_l +. x[&peak_area + i * 4]_l;
    }
    i++;
  }
  R6 = x[0x2136 + nuclide_count * 4];
  if ((x[&nuclide_area + nuclide_count * 4] | x[0x2135 + nuclide_count * 4] | x[0x2136 + nuclide_count * 4] | x[0x2137 + nuclide_count * 4]) != 0) {
    x[&nuclide_order + nuclide_count] = nuclide_count;
    t3 = nuclide_count;
    nuclide_count++;
    x[&nuclide_rec + t3 * 2]_w = 0x00FF;
    R6 = HI(t3 * 2);
  }
  while (1) {
    k = 0;
    i = 1;
    while (1) {
      if (i >= nuclide_count) {
        break;
      }
      R6 = x[0x2136 + x[0x3DB3 + i] * 4];
      if ((x[&nuclide_area + x[0x3DB3 + i] * 4]_l < x[&nuclide_area + x[&nuclide_order + i] * 4]_l /*float*/)) {
        k_w = x[0x3DB3 + i] + 0x0100;
        x[0x3DB3 + i] = x[&nuclide_order + i];
        x[&nuclide_order + i] = j;
      }
      i++;
    }
    if (k == 0) break;
  }
  list_next = k;
  list_page = k;
  if ((0 < nuclide_count)) {
    list_return_p = next_state_p;
    goto_address(c:nuclide_list_page);
  }
  text_pos(0, 6);
  print("NO NUCLIDES HAVE   BEEN FOUND");
  text_pos(0, 0x0E);
  print("LONG PRESS DOWN   TO CONTINUE   ");
  wait_key({R6,0xB2}, 0x0E);
  goto_state(&next_state);
}

/* 0315A  fill the result menu at F000, six lines a page */
void nuclide_list_page()
{
  i = 0;
  while (1) {
    if (i >= 0xCF) break;
    x[&result_menu + i] = c[&tab_result_menu + i];
    i++;
  }
  k = 8;
  i = 0;
  while (1) {
    if ((~(x[0x21C7 + x[&nuclide_order + list_next] * 2]) | x[&nuclide_rec + x[&nuclide_order + list_next] * 2]) == 0) {
      sprintf(x:(&result_menu + k), "N.I.   %7.0f", x[&nuclide_area + x[&nuclide_order + list_next] * 4]_l);
    } else {
      sprintf(x:(&result_menu + k), "%s%7.0f", x:(0xE00C + x[&nuclide_rec + x[&nuclide_order + list_next] * 2]_w), x[&nuclide_area + x[&nuclide_order + list_next] * 4]_l);
    }
    k += 0x1D;
    i++;
    list_next++;
    if (i != 6) {
      if (list_next != nuclide_count) {
        continue;
      }
    }
    result_menu[3] = i + 1;
    x[0xEFFF + k] = 6;
    if (list_next == nuclide_count) {
      sprintf(x:({list_next ^ nuclide_count,0} + (k + 0xF000)), "RETURN");
      x[0xF011 + k]_p = list_return_p;
    } else {
      sprintf(x:(&result_menu + k), "-MORE-");
      word1_w = 0x315A;
      ptr1_p = &word1;
      x[0xF011 + k]_p = ptr69:(word1_w);
    }
    list_page++;
    next_state_p = 0x540105;
    x1F4B = 1;
    goto_state(&next_state);
  }
}

/* 03378 */
void state_library_page()
{
  t1 = LO((list_page - 1) * 6) + i;
  i = LO((list_page - 1) * 6) + i;
  ptr2_w = HI(x[&nuclide_rec + x[&nuclide_order + t1] * 2]_w + 0xE000) + 0x0200;
  ptr2[2] = x[0x21C7 + x[&nuclide_order + t1] * 2];
  screen_title(c:cBC24, x[&nuclide_rec + x[&nuclide_order + t1] * 2]);
  if ((~(x[0x21C7 + x[&nuclide_order + i] * 2]) | x[&nuclide_rec + x[&nuclide_order + i] * 2]) != 0) {
    text_pos(0, 3);
    t2 = sprintf(&text_buf, "%s   %bu/%bu", ptr2_p + 0x000C, *[ptr2_p], *[ptr2_p + 1]);
    print(&text_buf);
    k = 5;
    i = 0;
    R6 = HI(t2);
    while (1) {
      if (i >= 5) {
        break;
      }
      if ((*[ptr2_p + i * 2 + 2 + 1] | *[ptr2_p + i * 2 + 2]) == 0) {
        break;
      }
      if ((*[ptr2_p + i * 2 + 2] < 0 /*signed*/)) {
        line_sign = 0xFF;
        C = (*[ptr2_p + i * 2 + 2] < 0 /*signed*/);
        R4 = *[ptr2_p + i * 2 + 2];
        R5 = *[ptr2_p + i * 2 + 2 + 1];
      } else {
        line_sign = 1;
        C = (*[ptr2_p + i * 2 + 2] < 0 /*signed*/);
        R4 = *[ptr2_p + i * 2 + 2];
        R5 = *[ptr2_p + i * 2 + 2 + 1];
      }
      energy_window({rlc(line_sign, C) - rlc(line_sign, C) - CY((line_sign & 0x80)),line_sign} * R4R5);
      n4 = 0x3F;
      j = 0;
      while (1) {
        if (j >= peak_count) break;
        if (x[&peak_energy + j * 4]_l >= float(win_low_w) /*float*/) {
          if (x[&peak_energy + j * 4]_l != float(win_high_w)) {
            if (x[&peak_energy + j * 4]_l >= float(win_high_w) /*float*/) goto L34F7;
          }
          n4 = 0x2A;
          px = j;
          break;
        }
L34F7:
        j++;
      }
      text_pos(0, k);
      t3 = sprintf(&text_buf, "%c%4d ", n4, {rlc(line_sign, C) - rlc(line_sign, C) - CY((line_sign & 0x80)),line_sign} * {*[ptr2_p + i * 2 + 2],*[ptr2_p + i * 2 + 2 + 1]});
      print(&text_buf);
      R6 = HI(t3);
      if (n4 == 0x2A) {
        A = px;
        R0 = 2;
        R6 = rlc(px, C) - rlc(px, C) - CY((px & 0x80));
        while (1) {
          t4 = R0 - 1 != 0;
          R0 = R0 - 1;
          R6 = HI(R6A * 2);
          A = A * 2;
          if (!t4) break;
        }
        fwhm_text(x:(A + 0x1200 + {R6,0xA9}));
        print(&text_buf);
        A = px;
        R0 = 2;
        R6 = rlc(px, C) - rlc(px, C) - CY((px & 0x80));
        while (1) {
          t5 = R0 - 1 != 0;
          R0 = R0 - 1;
          R6 = HI(R6A * 2);
          A = A * 2;
          if (!t5) break;
        }
        t6 = area_text(x:(A + 0x1200 + {R6,0xF9}));
        print(&text_buf);
        R6 = HI(t6);
      }
      k++;
      k++;
      i++;
    }
    text_pos(0, 0x0E);
    print("LONG PRESS DOWN   TO CONTINUE   ");
    R5 = 0x0E;
    goto L35C8;
  }
  t7 = peak_table({x[&nuclide_rec + x[&nuclide_order + i] * 2],1});
  R5 = BYTE2(t7);
  R6 = BYTE1(t7);
L35C8:
  wait_key({R6,0xB2}, R5);
  goto_state(&next_state);
}

/* 035D7 */
void state_peak_analysis(R6)
{
  t1 = screen_title(c:cBB9E, R6);
  text_pos(2, 8);
  print("COMPUTING ...");
  far_call(0);
  lcd_clear_text();
  if (peak_count != 0) {
    t2 = peak_table({HI(t1),0});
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

/* 03624  R7 = 1: only peaks no nuclide has used  called from 35C5 3600 */
R5R6 peak_table(R6R7)
{
  only_unused = R7;
  text_pos(0, 2);
  print("PPkeV FWHM  AREA");
  peak_no_w = 0;
  R5 = 2;
  while (1) {
    if (only_unused != 0) {
      if (x[&peak_used + peak_no] == 0) goto L3657;
    } else {
L3657:
      if ((5 < peak_line)) {
        peak_line = 0;
        text_pos(5, 0x0F);
        print("-more-");
        wait_key({R6,0xB2}, 0x0F);
        lcd_clear_text();
        text_pos(0, 2);
        print("PPkeV FWHM  AREA");
      }
      text_pos(0, peak_line * 2 + 4);
      sprintf(&text_buf, "%4.0f", x[&peak_energy + peak_no * 4]_l);
      print(&text_buf);
      text_pos(5, peak_line * 2 + 4);
      fwhm_text(x:(LO(peak_no * 4) + 0x1200 + {HI(peak_no * 4),0xA9}));
      print(&text_buf);
      text_pos(9, peak_line * 2 + 4);
      t1 = area_text(x:(LO(peak_no * 4) + 0x1200 + {HI(peak_no * 4),0xF9}));
      print(&text_buf);
      peak_line++;
      R5 = BYTE2(t1);
      R6 = BYTE1(t1);
    }
    t2 = peak_no + 1;
    peak_no++;
    if (t2 >= peak_count) break;
  }
  return {R4,R5,R6,peak_count};
}

/* 03743  build and send one 230h byte record  called from 1BDF 388F */
void spectrum_send()
{
  com_on();
  store_times();
  header_build(0x0230, 0x41);
  ptr1_p = &real_ms;
  t1 = checksum ^ real_ms[3];
  checksum = checksum ^ real_ms[3];
  checksum = real_ms[2] ^ t1;
  checksum = real_ms[1] ^ (real_ms[2] ^ t1);
  checksum = real_ms ^ (real_ms[1] ^ (real_ms[2] ^ t1));
  x1D34 = real_ms[3];
  x1D35 = real_ms[2];
  x1D36 = real_ms[1];
  x1D37 = real_ms;
  n3_w = 0x0033;
  n1_w = 2;
  while (1) {
    if (n1 >= 1 /*signed*/) break;
    ptr1_w = HI(n1_w * 2 + 5) + 0x0200;
    ptr1[2] = n1[1] * 2 + 5;
    t2 = checksum ^ x[n1_w * 2 + 6];
    checksum = checksum ^ x[n1_w * 2 + 6];
    checksum = x[n1_w * 2 + 5] ^ t2;
    t3 = x[n1_w * 2 + 5];
    x[&out_buf + n3_w] = x[n1_w * 2 + 6];
    n3[1]++;
    R5 = t3;
    if (n3[1] == 0) {
      n3++;
    }
    x[&out_buf + n3_w] = R5;
    n3[1]++;
    if (n3[1] == 0) {
      n3++;
    }
    n1[1]++;
    if (n1[1] == 0) {
      n1++;
    }
  }
  out_checksum = checksum;
  com_send(0x0230, &out_buf);
  com_wait_tx();
  com_off();
}

/* 0384E */
void state_output_spectrum(R6)
{
  t1 = screen_title(c:cBE3C, R6);
  text_pos(0, 6);
  print("PRESS BUTTON UP");
  text_pos(0, 8);
  print("   TO START");
  text_pos(0, 0x0A);
  print(" DATA TRANSFER");
  key_flush();
  wait_key({HI(t1),0x33}, 0x0A);
  spectrum_send();
  goto_state(&next_state);
}

/* 0389C  write one record to the store  called from 1BBE 3ABB */
void spectrum_store()
{
  rec_end_p = x[{LO(rec_count * 3) + HI(rec_count[1] * 3 + 0x2583),rec_count[1] * 3 + 0x83}]_p;
  store_times();
  header_store(0x41);
  ptr2_p = &real_ms;
  rec_addr_w = rec_addr_w;
  bank0_write(*[ptr2_p + 3], ?(), ?());
  rec_addr_w = rec_addr_w;
  bank0_write(*[ptr2_p + 2], ?(), ?());
  rec_addr_w = rec_addr_w;
  bank0_write(*[ptr2_p + 1], ?(), ?());
  rec_addr_w = rec_addr_w;
  bank0_write(*[ptr2_p], ?(), ?());
  ptr2_p = &spectrum;
  n3_w = 4;
  while (1) {
    if (n3 >= 2) break;
    rec_addr_w = rec_addr_w;
    bank0_write(*[ptr2_p + n3_w + 1], ?(), ?());
    rec_addr_w = rec_addr_w;
    bank0_write(*[ptr2_p + n3_w], ?(), ?());
    t1 = carry(2, n3[1]);
    n3[1] += 2;
    n3 += CY(t1);
  }
  x[{LO(rec_count * 3) + HI(rec_count[1] * 3 + 0x2586),rec_count[1] * 3 + 0x86}]_p = rec_end_p;
  t2 = rec_count[1] + 1;
  rec_count[1]++;
  if (t2 == 0) {
    rec_count++;
  }
  t3 = spec_count[1] + 1;
  spec_count[1]++;
  if (t3 == 0) {
    spec_count++;
  }
}

/* 03A78 */
void state_store_spectrum(R6)
{
  screen_title(c:cBEC2, R6);
  key_flush();
  rec_end_p = x[{LO(rec_count * 3) + HI(rec_count[1] * 3 + 0x2583),rec_count[1] * 3 + 0x83}]_p;
  if ((x[{LO(rec_count * 3) + HI(rec_count[1] * 3 + 0x2583),rec_count[1] * 3 + 0x83} + 1]_w < 0xFDE7)) {
    spectrum_store();
    text_pos(1, 5);
    sprintf(&text_buf, "SPECTRUM #%4u", spec_count_w);
    print(&text_buf);
    text_pos(0, 7);
    print("STORED IN MEMORY");
    text_pos(0, 0x0A);
    print("AVAILABLE SPACE");
    text_pos(0, 0x0C);
    n3_w = x[{LO(rec_count * 3) + HI(rec_count[1] * 3 + 0x2583),rec_count[1] * 3 + 0x83} + 1]_w;
    t1 = sprintf(&text_buf, "FOR%4u SPECTRA", (0xFFFF - n3_w) / 0x0215);
    print(&text_buf);
    R6 = HI(t1);
    goto L3BB2;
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
L3BB2:
  text_pos(0, 0x0E);
  print("LONG PRESS DOWN   TO CONTINUE   ");
  wait_key({R6,0xB2}, 0x0E);
  goto_state(&next_state);
}

/* 03BD1 */
void state_rois(R6)
{
  screen_title(c:cB7F4, R6);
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
  n4 = LO(i * 9);
  px = c[{LO(i * 9) * 2 - LO(i * 9) * 2 - CY((LO(i * 9) & 0x80)),0x40} + (LO(i * 9) + 0xD300)] - 1;
  py = c[{LO(i * 9) * 2 - LO(i * 9) * 2 - CY((LO(i * 9) & 0x80)),0x41} + (LO(i * 9) + 0xD300)];
  t1 = {LO(i * 9) * 2 - LO(i * 9) * 2 - CY((LO(i * 9) & 0x80)),0x41} + (LO(i * 9) + 0xD300);
  gfx_pos(px, c[{LO(i * 9) * 2 - LO(i * 9) * 2 - CY((LO(i * 9) & 0x80)),0x41} + (LO(i * 9) + 0xD300)]);
  t2 = gfx_row(t1, DPH1DPL1, 3);
  j = 1;
  R5 = BYTE2(t2);
  while (1) {
    if ((c[{rlc(n4, C) - rlc(n4, C) - CY((n4 & 0x80)),0x42} + (n4 + 0xD300)] < j)) break;
    t3 = gfx_row({rlc(n4, C) - rlc(n4, C) - CY((n4 & 0x80)),0x42} + (n4 + 0xD300), DPH1DPL1, 0xFF);
    j++;
    R5 = BYTE2(t3);
  }
  t4 = rlc(n4, C) - rlc(n4, C) - CY((n4 & 0x80));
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
        n4 = LO(j * 9);
        px = c[{LO(j * 9) * 2 - LO(j * 9) * 2 - CY((LO(j * 9) & 0x80)),0x40} + (LO(j * 9) + 0xD300)];
        py = c[{LO(j * 9) * 2 - LO(j * 9) * 2 - CY((LO(j * 9) & 0x80)),0x41} + (LO(j * 9) + 0xD300)];
        text_pos(px, c[{LO(j * 9) * 2 - LO(j * 9) * 2 - CY((LO(j * 9) & 0x80)),0x41} + (LO(j * 9) + 0xD300)]);
        t5 = table_ptr(0, c:(0xD343 + {rlc(n4, C) - rlc(n4, C) - CY((n4 & 0x80)),n4}));
        ptr1 = BYTE2(t5);
        ptr1[1] = BYTE1(t5);
        ptr1[2] = LO(t5);
        ptr1[1]_w += {LO(p_range * 4),HI(p_range * 4)};
        t6 = sprintf(&text_buf, "%3bu", *[ptr1_p]);
        print(&text_buf);
        j++;
        R5 = BYTE2(t6);
      }
      n4 = LO(i * 9);
      px = c[{LO(i * 9) * 2 - LO(i * 9) * 2 - CY((LO(i * 9) & 0x80)),0x40} + (LO(i * 9) + 0xD300)];
      py = c[{LO(i * 9) * 2 - LO(i * 9) * 2 - CY((LO(i * 9) & 0x80)),0x41} + (LO(i * 9) + 0xD300)];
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
      case 0x10: case 0x11: goto L3E10;
      case 0x12: case 0x13: goto L3DDB;
      case '0': goto L3E49;
      case '1': goto L3F7B;
      case '2': goto L3E37;
      case '3': goto L3E25;
      case 0xB2: goto L4094;
      default: goto L409D;
    }
L3DDB:
    gfx_pos(px - 1, py);
    j = 0;
    while (1) {
      if ((c[{rlc(n4, C) - rlc(n4, C) - CY((n4 & 0x80)),0x42} + (n4 + 0xD300)] < j)) break;
      gfx_row({rlc(n4, C) - rlc(n4, C) - CY((n4 & 0x80)),0x42} + (n4 + 0xD300), DPH1DPL1, 0);
      j++;
    }
    gfx_show();
    goto L409D;
L3E10:
    text_pos(px + 1, py);
    print("   ");
    goto L409D;
L3E25:
    if ((0 < i)) {
      i--;
    } else {
      i = 5;
      goto L409D;
L3E37:
      if ((i < 5)) {
        i++;
      } else {
        i = 0;
        goto L409D;
L3E49:
        t9 = table_ptr(0, c:(0xD343 + {rlc(n4, C) - rlc(n4, C) - CY((n4 & 0x80)),n4}));
        ptr1 = BYTE2(t9);
        ptr1[1] = BYTE1(t9);
        ptr1[2] = LO(t9);
        ptr1[1]_w += {LO(p_range * 4),HI(p_range * 4)};
        t10 = *[ptr1_p] - c[{n4 * 2 - n4 * 2 - CY((n4 & 0x80)),0x48} + (n4 + 0xD300)];
        *(ptr1_p) = *[ptr1_p] - c[{n4 * 2 - n4 * 2 - CY((n4 & 0x80)),0x48} + (n4 + 0xD300)];
        R6 = c[{n4 * 2 - n4 * 2 - CY((n4 & 0x80)),0x46} + (n4 + 0xD300)];
        if (c[{n4 * 2 - n4 * 2 - CY((n4 & 0x80)),0x46} + (n4 + 0xD300)] >= t10) {
          if (*[ptr1_p] >= c[{rlc(n4, c[{n4 * 2 - n4 * 2 - CY((n4 & 0x80)),0x46} + (n4 + 0xD300)] >= t10) - rlc(n4, c[{n4 * 2 - n4 * 2 - CY((n4 & 0x80)),0x46} + (n4 + 0xD300)] >= t10) - CY((n4 & 0x80)),0x47} + (n4 + 0xD300)]) goto L3EEE;
        }
        *(ptr1_p) = R6;
L3EEE:
        peak_line[1]_w = i >> 1;
        roi_limit_from();
        if ((x[0xFE0C + p_range * 4] < x[0xFE13 + p_range * 4])) {
          x[0xFE13 + p_range * 4] = x[0xFE0C + p_range * 4];
        }
        roi_limit_from();
        if ((x[0xFE0B + p_range * 4] < x[&p_roi_to + p_range * 4])) {
          x[&p_roi_to + p_range * 4] = x[0xFE0B + p_range * 4];
        }
        roi_limit_from();
        goto L409D;
L3F7B:
        t11 = table_ptr(0, c:(0xD343 + {rlc(n4, C) - rlc(n4, C) - CY((n4 & 0x80)),n4}));
        ptr1 = BYTE2(t11);
        ptr1[1] = BYTE1(t11);
        ptr1[2] = LO(t11);
        ptr1[1]_w += {LO(p_range * 4),HI(p_range * 4)};
        t12 = ptr1_p;
        t13 = n4 * 2 - n4 * 2 - CY((n4 & 0x80));
        t14 = n4;
        add_byte_at(ptr1_p, c[{n4 * 2 - n4 * 2 - CY((n4 & 0x80)),0x48} + (n4 + 0xD300)]);
        if ((c[{t13,0x46} + (t14 + 0xD300)] < *[t12])) {
          *(t12) = c[{rlc(n4, c[{t13,0x46} + (t14 + 0xD300)] >= *[t12]) - rlc(n4, c[{t13,0x46} + (t14 + 0xD300)] >= *[t12]) - CY((n4 & 0x80)),0x47} + (n4 + 0xD300)];
        }
        peak_line[1]_w = i >> 1;
        roi_limit_to();
        if ((x[0xFE0B + p_range * 4] < x[&p_roi_to + p_range * 4])) {
          x[0xFE0B + p_range * 4] = x[&p_roi_to + p_range * 4];
        }
        roi_limit_to();
        if ((x[0xFE0C + p_range * 4] < x[0xFE13 + p_range * 4])) {
          x[0xFE0C + p_range * 4] = x[0xFE13 + p_range * 4];
        }
        roi_limit_to();
        goto L409D;
L4094:
        goto_state(&next_state);
      }
    }
L409D:
    sprintf(&msg_buf, "*C%c%c", 0, key);
    t15 = remote_send4(&msg_buf);
    if (key != 0x32) {
      if (key != 0x33) {
        R5 = BYTE2(t15);
        R6 = BYTE1(t15);
        continue;
      }
    }
    n4 = LO(i * 9);
    px = c[{LO(i * 9) * 2 - LO(i * 9) * 2 - CY((LO(i * 9) & 0x80)),0x40} + (LO(i * 9) + 0xD300)] - 1;
    py = c[{LO(i * 9) * 2 - LO(i * 9) * 2 - CY((LO(i * 9) & 0x80)),0x41} + (LO(i * 9) + 0xD300)];
    t16 = {LO(i * 9) * 2 - LO(i * 9) * 2 - CY((LO(i * 9) & 0x80)),0x41} + (LO(i * 9) + 0xD300);
    gfx_pos(px, c[{LO(i * 9) * 2 - LO(i * 9) * 2 - CY((LO(i * 9) & 0x80)),0x41} + (LO(i * 9) + 0xD300)]);
    t17 = gfx_row(t16, DPH1DPL1, 3);
    j = 1;
    R5 = BYTE2(t17);
    while (1) {
      if ((c[{rlc(n4, C) - rlc(n4, C) - CY((n4 & 0x80)),0x42} + (n4 + 0xD300)] < j)) break;
      t18 = gfx_row({rlc(n4, C) - rlc(n4, C) - CY((n4 & 0x80)),0x42} + (n4 + 0xD300), DPH1DPL1, 0xFF);
      j++;
      R5 = BYTE2(t18);
    }
    t19 = rlc(n4, C) - rlc(n4, C) - CY((n4 & 0x80));
    gfx_show();
    R6 = t19;
  }
}

/* 04135  called from 3EFB 3F38 3F75 */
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

/* 0419F  called from 4013 4051 408F */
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

/* 0420A  ROI, counts, time, or the peak under the cursor  called from 2215 2609 2825 */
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
      if (total_counts_l != 0x000F423F) {
        if (total_counts_l >= 0x000F423F) goto L42BE;
      }
      goto L433D;
L42BE:
      t1 = sprintf(&text_buf, "CO%2lu.%02luM", total_counts_l / 0x000F4240, (total_counts_l - total_counts_l / 0x000F4240 * 0x000F4240) / 10000);
      R6 = HI(t1);
      goto L4480;
L433D:
      t2 = sprintf(&text_buf, "CO%6lu", total_counts_l);
      R6 = HI(t2);
      goto L4480;
    }
    sprintf(&text_buf, "RI#   %bu ", j + 1);
    print(&text_buf);
    if (x[&roi_counts + j * 4]_l != 0x000F423F) {
      if (x[&roi_counts + j * 4]_l >= 0x000F423F) goto L43AF;
    }
    goto L4451;
L43AF:
    t3 = sprintf(&text_buf, "CO%2lu.%02luM", x[&roi_counts + j * 4]_l / 0x000F4240, (x[&roi_counts + j * 4]_l - x[&roi_counts + j * 4]_l / 0x000F4240 * 0x000F4240) / 10000);
    R6 = HI(t3);
    goto L4480;
L4451:
    t4 = sprintf(&text_buf, "CO%6lu", x[&roi_counts + j * 4]_l);
    R6 = HI(t4);
L4480:
    print(&text_buf);
    return;
  }
  i = 0;
  text_pos(7, 2);
  A = spec_count;
  if (spec_count == 0) {
    A = spec_count[1];
  }
  if (A != 0) {
    if (stored_view) {
      sprintf(&text_buf, "%4u STOP", view_no_w);
    } else {
      sprintf(&text_buf, "%4u STOP", spec_count_w);
    }
  } else {
    if (stored_view) {
      sprintf(&text_buf, "%4u STOP", view_no_w);
    } else {
      sprintf(&text_buf, "     STOP");
    }
  }
  print(&text_buf);
  text_pos(0, 0x0E);
  sprintf(&text_buf, "RI#   %bu ", i);
  print(&text_buf);
  if (total_counts_l != 0x000F423F) {
    if (total_counts_l >= 0x000F423F) goto L4591;
  }
  goto L460F;
L4591:
  sprintf(&text_buf, "CO%2lu.%02luM", total_counts_l / 0x000F4240, (total_counts_l - total_counts_l / 0x000F4240 * 0x000F4240) / 10000);
  goto L4632;
L460F:
  sprintf(&text_buf, "CO%6lu", total_counts_l);
L4632:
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
    peak_col = LO(int(x[&peak_ch + i * 4]_l +. 0.5f));
    if (cursor_ch == peak_col) {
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
      nuc_i = 0;
      R6 = t7;
      while (1) {
        if (nuc_i >= nuclide_count) {
          goto L48F6;
        }
        line_i = 0;
        while (1) {
          if (line_i >= 5) {
            break;
          }
          if (x[0xE002 + x[&nuclide_rec + nuc_i * 2]_w + {HI(line_i * 2),LO(line_i * 2)}]_w == 0) {
            R6 = HI(x[&nuclide_rec + nuc_i * 2]_w + {HI(line_i * 2),LO(line_i * 2)});
            break;
          }
          if ((x[0xE002 + x[&nuclide_rec + nuc_i * 2]_w + {HI(line_i * 2),LO(line_i * 2)}] < 0 /*signed*/)) {
            line_sign = 0xFF;
            R4R5 = x[0xE002 + x[&nuclide_rec + nuc_i * 2]_w + {HI(line_i * 2),LO(line_i * 2)}]_w;
            C = (x[0xE002 + x[&nuclide_rec + nuc_i * 2]_w + {HI(line_i * 2),LO(line_i * 2)}] < 0 /*signed*/);
          } else {
            line_sign = 1;
            R4R5 = x[0xE002 + x[&nuclide_rec + nuc_i * 2]_w + {HI(line_i * 2),LO(line_i * 2)}]_w;
            C = (x[0xE002 + x[&nuclide_rec + nuc_i * 2]_w + {HI(line_i * 2),LO(line_i * 2)}] < 0 /*signed*/);
          }
          energy_window({rlc(line_sign, C) - rlc(line_sign, C) - CY((line_sign & 0x80)),line_sign} * R4R5);
          R6 = x[0x125B + i * 4];
          if (x[&peak_energy + i * 4]_l >= float(win_low_w) /*float*/) {
            if (x[&peak_energy + i * 4]_l != float(win_high_w)) {
              R6 = x[0x125B + i * 4];
              if (x[&peak_energy + i * 4]_l >= float(win_high_w) /*float*/) goto L48E7;
            }
            text_pos(8, 2);
            t8 = x[&nuclide_rec + nuc_i * 2];
            print(x:(0xE00C + x[&nuclide_rec + nuc_i * 2]_w));
            nuc_i = nuclide_count;
            R6 = t8;
            break;
          }
L48E7:
          line_i++;
        }
        nuc_i++;
      }
    }
    t9 = BYTE1(int(x[&peak_ch + i * 4]_l +. 0.5f));
    i++;
    R6 = t9;
  }
L48F6:
}

/* 048F7  counts in each region to 1F53..  called from 2212 27C6 */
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

/* 049C5  called from 1EEB 7476 */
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
    if (!t2) break;
  }
}

/* 049DC  new gain from the Cs peak channel; 1 = not possible  called from 7685 */
R7 gain_adjust()
{
  if (this_ch_l != 10f) {
    if (this_ch_l >= 10f /*float*/) goto L49F7;
  }
  goto L4AF3;
L49F7:
  if ((this_ch_l < 256f /*float*/)) {
    if (p_range == 0) {
      f_target_l = 110f;
    } else {
      f_target_l = 55f;
    }
    f4_l = f_target_l /. this_ch_l;
    f4_l = (122f +. gain_f_l) *. f4_l;
    f4_l = f4_l -. 122f;
    gain_f_l = f4_l;
    if (gain_f_l >= 10f /*float*/) {
      if (gain_f_l == 250f) goto L4AC1;
      if ((gain_f_l < 250f /*float*/)) goto L4AC1;
    }
    return 1;
L4AC1:
    gain = LO(int(0.5f +. gain_f_l));
    gain_f_l = float(LO(int(0.5f +. gain_f_l)));
    dac_write(0x2113, gain);
    return 0;
  }
L4AF3:
  return 1;
}

/* 04AF6  line energy R6:R7 to 1F6B (low) and 1F42 (high)  called from 2E02 348D 486A */
void energy_window(R6R7)
{
  peak_line[3] = R6;
  x3E2E = R7;
  R4R5 = peak_line[3]_w;
  if ((peak_line[3]_w < 0x0064 /*signed*/)) {
    win_half_l = 0.15f;
  }
  if (R4R5 >= 0x0064 /*signed*/) {
    if ((R4R5 < 0x012C /*signed*/)) {
      win_half_l = 0.04f;
    }
  }
  if (R4R5 >= 0x012C /*signed*/) {
    if ((R4R5 < 0x07D0 /*signed*/)) {
      win_half_l = 0.03f;
    }
  }
  if (R4R5 >= 0x07D0 /*signed*/) {
    win_half_l = 0.03f;
  }
  f1_l = float(R4R5);
  win_half_l = win_half_l *. f1_l;
  win_low = BYTE1(int(f1_l -. win_half_l));
  win_low[1] = LO(int(f1_l -. win_half_l));
  win_high = BYTE1(int(win_half_l +. f1_l));
  win_high[1] = LO(int(win_half_l +. f1_l));
  if (peak_line[3]_w >= 0x07D0 /*signed*/) {
    t1 = carry(win_high[1], LO(int(win_half_l)));
    win_high[1] += LO(int(win_half_l));
    win_high += BYTE1(int(win_half_l)) + CY(t1);
  }
}

/* 04BF2  called from 3746 38C7 */
void store_times()
{
  if (p_ana_livetime != 0) {
    real_ms_l = dead_sum_l;
    other_time_w = seconds_w;
    return;
  }
  real_ms_l = 1000;
  real_ms_l = real_ms_l * seconds_w;
  long1_l = dead_sum_l;
  long1_l = dead_sum_l + 500;
  long1[3] = LO((dead_sum_l + 500) / 1000);
  long1[2] = BYTE1((dead_sum_l + 500) / 1000);
  long1[1] = BYTE2((dead_sum_l + 500) / 1000);
  long1 = BYTE3((dead_sum_l + 500) / 1000);
  other_time = BYTE1((dead_sum_l + 500) / 1000);
  other_time[1] = LO((dead_sum_l + 500) / 1000);
}

/* 04C78  called from 1EC0 27BA 4642 */
R6 time_text()
{
  if (p_ana_livetime != 0) {
    t1 = sprintf(&text_buf, "CT%5u ST %5u", seconds_w, p_ana_time_w);
    return;
  }
  t2 = sprintf(&text_buf, "LT%5u ST %5u", seconds_w, p_ana_time_w);
}

/* 04CDC  called from 3576 36F2 */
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

/* 04D52  called from 359C 371E */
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

/* 04DD6  called from 261F 275D */
R4R5R6R7 channel_to_energy(R4R5R6R7)
{
  x3E35_l = R4R5R6R7;
  if (p_range == 0) {
    x3E35_l = x3E35_l /. 2f;
  }
  energy_l = p_e0_l;
  energy_l = energy_l +. x3E35_l *. p_e1_l;
  energy_l = energy_l +. x3E35_l *. p_e2_l *. x3E35_l;
  if ((energy_l < 0 /*float*/)) {
    energy_l = 0;
  }
  return energy_l;
}

/* 050F8 */
void state_survey(R6, R0)
{
  if (p_survey_output != 1) {
    if (p_survey_output == 2) goto L511C;
    if (p_survey_output == 0) {
      screen_title(c:cB900, R6);
    }
  } else {
    screen_title(c:cC054, R6);
    goto L5125;
L511C:
    screen_title(c:cBFCE, R6);
  }
L5125:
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
    x[&cps_hist + i * 2]_w = 0;
    if ((i < 0x0B)) {
      x[&tick_ring + i * 2]_w = 0;
    }
    i++;
  }
  cps_pos = 0;
  cps_draw_pos = 0;
  counts_period_l = 0;
  counts_second_l = 0;
  counts_last_l = 0;
  click_level_w = 0x03E8;
  live_ms_sum_l = 0;
  grid_shift = 5;
  alarm_dash = 1;
  scale_no = 9;
  seconds_w = 0;
  peak_col = 0;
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
    gfx_bitmap(DPH1DPL1, c:cC22F);
    gfx_pos(9, 4);
    gfx_bitmap(DPH1DPL1, c:cB0AC);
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
      goto L5377;
    }
    sound_on();
    rec_end_p = x[{LO(rec_count * 3) + HI(rec_count[1] * 3 + 0x2583),rec_count[1] * 3 + 0x83}]_p;
    if ((x[{LO(rec_count * 3) + HI(rec_count[1] * 3 + 0x2583),rec_count[1] * 3 + 0x83} + 1]_w < 0xFDE7)) {
      EX1 = 0;
      header_store(0x53);
      x[{LO(rec_count * 3) + HI(rec_count[1] * 3 + 0x2586),rec_count[1] * 3 + 0x86}]_p = rec_end_p;
      t6 = rec_count[1] + 1;
      rec_count[1]++;
      R6 = rec_count;
      if (t6 == 0) {
        rec_count++;
      }
      t7 = carry(survey_bytes[1], 0x15);
      survey_bytes[1] += 0x15;
      survey_bytes += CY(t7);
      storing = 1;
      EX1 = 1;
      goto L537A;
    }
    storing = 0;
    t8 = rec_count;
    text_pos(5, 7);
    print("MF");
    gfx_pos(0, 0);
    gfx_bitmap(DPH1DPL1, c:cB900);
    gfx_show();
    beep(0x42);
    R6 = t8;
    goto L537A;
  }
  com_on();
  header_build(0, 0x53);
  t9 = com_send(0x002F, &out_buf);
  com_wait_tx();
  p_survey_sound = 0;
  R6 = HI(t9);
  goto L537A;
L5377:
  sound_on();
L537A:
  beep_left = 0;
  ana_running = 0;
  clock_on = 1;
  survey_ready = 0;
  tick_counts_ready = 0;
  slave_first_done = 0;
  dose_running = 1;
  first_block = 1;
  while (1) {
    if (survey_ready) {
      counts_period_l = counts_period_l * 1000;
      counts_period_l = counts_period_l / live_ms_sum_l;
      if ((counts_period_l < 65536)) {
        cps_w = counts_period[2]_w;
        overflow = 0;
        C = (counts_period_l < 65536);
      } else {
        cps_w = 0xFFFF;
        overflow = 1;
        C = (counts_period_l < 65536);
      }
      counts_period_l = 0;
      x[&cps_hist + {rlc(cps_pos, C) - rlc(cps_pos, C) - CY((cps_pos & 0x80)),cps_pos} * 2]_w = cps_w;
      live_ms_sum_l = 0;
      cps_max_w = 0;
      n1_w = 0;
      while (1) {
        if (n1_w >= 0x003C /*signed*/) break;
        if ((cps_max_w < x[&cps_hist + n1_w * 2]_w)) {
          cps_max_w = x[&cps_hist + n1_w * 2]_w;
        }
        n1[1]++;
        if (n1[1] == 0) {
          n1++;
        }
      }
      if (first_block) {
        t10 = carry(cps_max[1], cps_max[1]);
        cps_max[1] = cps_max[1] * 2;
        cps_max = rlc(cps_max, t10);
        if (p_survey_sound != 0) {
          if (p_survey_sound == 1) {
            f1_l = float(cps_w);
            t11 = sqrt(f1_l /. 20f, 0x13EC, R2);
            f1_l = t11;
            click_level = BYTE1(int(2f *. f1_l));
            click_level[1] = LO(int(2f *. f1_l));
            t12 = carry(click_level[1], LO(cps_w / 0x0014));
            click_level[1] += LO(cps_w / 0x0014);
            click_level += HI(cps_w / 0x0014) + CY(t12);
          } else {
            click_level_w = p_survey_sound / 0x14;
          }
          if ((click_level_w < 0x00FA)) {
            pitch_slope_l = 1950f;
            pitch_slope_l = pitch_slope_l /. float(0x03E8 - click_level_w);
            pitch_offset_l = 50f;
            pitch_offset_l = pitch_offset_l -. float(click_level_w) *. pitch_slope_l;
            sound_on();
          }
        }
      }
      A = p_survey_scale;
      if (p_survey_scale == 0) {
        A = p_survey_scale[1];
      }
      if (A == 0) {
        i = A;
        while (1) {
          if (i >= 0x0A) {
            goto L569D;
          }
          if ((cps_max_w < c[&tab_survey_scales + i * 2]_w)) {
            if ((scale_no < i)) {
              scale_max_w = c[&tab_survey_scales + i * 2]_w;
              scale_no = i;
              goto L569D;
            }
            if (scale_no == i) {
              scale_max_w = c[&tab_survey_scales + i * 2]_w;
              goto L569D;
            }
            if ((i < scale_no)) {
              if ((cps_max_w * 2 < c[&tab_survey_scales + i * 2]_w)) {
                scale_max_w = c[&tab_survey_scales + i * 2]_w;
                scale_no = i;
                goto L569D;
              }
            }
            scale_max_w = c[&tab_survey_scales + i * 2]_w;
          }
          i++;
        }
      }
      i = 0;
      while (1) {
        if (i >= 0x0A) break;
        R6R7 = c[&tab_survey_scales + i * 2]_w;
        A = p_survey_scale ^ c[&tab_survey_scales + i * 2];
        if (p_survey_scale == c[&tab_survey_scales + i * 2]) {
          A = p_survey_scale[1] ^ R7;
        }
        if (A == 0) {
          scale_max = R6;
          scale_max[1] = R7;
          break;
        }
        i++;
      }
L569D:
      text_pos(0x0C, 7);
      memcpy(0x2402, 5);
      print(&text_buf);
      survey_frame();
      if (p_survey_alarm_w != 0) {
        if ((p_survey_alarm_w < scale_max_w)) {
          if (p_survey_sound == 0) {
            t13 = alarm_dash + 1;
            alarm_dash++;
            R6R7 = p_survey_alarm_w;
            if ((3 < t13 /*signed*/)) {
              alarm_dash = 0;
            }
            long1_l = 0;
            long1[3] = R7;
            long1_p = R6;
            t14 = 126 * long1_l / scale_max_w;
            long1[3] = LO(126 * long1_l / scale_max_w);
            long1[2] = BYTE1(t14);
            long1[1] = BYTE2(t14);
            long1 = BYTE3(t14);
            px = LO(t14);
            n1_w = 0x0042;
            while (1) {
              if (n1_w >= 0x007C /*signed*/) break;
              pixel_set(0x2184, px, alarm_dash + n1[1]);
              t15 = carry(4, n1[1]);
              n1[1] += 4;
              n1 += CY(t15);
            }
          }
        }
      }
      t16 = cps_pos + 1;
      cps_pos++;
      if ((0x3B < t16 /*signed*/)) {
        cps_pos = 0;
        cps_draw_pos = 0x3B;
      } else {
        cps_draw_pos = cps_pos - 1;
      }
      long1_l = cps_w;
      t17 = BYTE3(126 * long1_l / scale_max_w);
      t18 = BYTE2(126 * long1_l / scale_max_w);
      t19 = BYTE1(126 * long1_l / scale_max_w);
      long1[3] = LO(126 * long1_l / scale_max_w);
      long1[2] = t19;
      long1[1] = t18;
      long1 = t17;
      R6 = long1[2];
      if (long1_l != 126) {
        if ((long1_l < 126)) goto L5802;
        px = 0x7E;
        text_pos(9, 7);
        print("OVF");
      } else {
L5802:
        px = long1[3];
        text_pos(9, 7);
        print("   ");
      }
      i = 0x41;
      while (1) {
        if ((0x43 < i)) break;
        j = 0;
        while (1) {
          if ((px < j)) break;
          pixel_set(DPHDPL, j, i);
          j++;
        }
        i++;
      }
      n4 = 0;
      n2_w = 0x2710;
      py = 2;
      if (slave_err != 0) {
        gfx_pos(1, 4);
        gfx_bitmap(DPH1DPL1, c:cC22F);
        gfx_pos(9, 4);
        gfx_bitmap(DPH1DPL1, c:cB0AC);
        sprintf(&msg_buf, "*!%c%c", 0, 1);
        t20 = remote_send4(&msg_buf);
        gfx_show();
        beep(0x42);
        dose_running = 0;
        R6 = HI(t20);
        break;
      }
      if ((cps_w < 2)) {
        if (first_block) goto L58F7;
        gfx_pos(1, 4);
        gfx_bitmap(DPH1DPL1, c:cC22F);
        gfx_pos(9, 4);
        gfx_bitmap(DPH1DPL1, c:cB0F0);
        sprintf(&msg_buf, "*!%c%c", 0, 3);
        t21 = remote_send4(&msg_buf);
        R6 = HI(t21);
      } else {
L58F7:
        if (p_survey_output != 2) {
          if (p_survey_output != 1) {
            goto L5A69;
          }
          if (!storing) {
            goto L5A69;
          }
          if ((rec_addr_w < 0xFFFB)) {
            ptr2_p = &cps;
            rec_addr_w = rec_addr_w;
            bank0_write(*[ptr2_p + 1], ?(), ?());
            rec_addr_w = rec_addr_w;
            bank0_write(*[ptr2_p], ?(), ?());
            rec_addr_w = rec_addr_w;
            bank0_write(0, ?(), ?());
            rec_addr_w = rec_addr_w;
            bank0_write(0, ?(), ?());
            x[{LO(rec_count * 3) + HI(rec_count[1] * 3 + 0x2583),rec_count[1] * 3 + 0x83}]_p = rec_end_p;
            t22 = carry(survey_bytes[1], 4);
            survey_bytes[1] += 4;
            survey_bytes += CY(t22);
            R6 = rec_count;
            goto L5A69;
          }
          storing = 0;
          text_pos(5, 7);
          print("MF");
          gfx_pos(0, 0);
          gfx_bitmap(DPH1DPL1, c:cB900);
          gfx_show();
          beep(0x42);
          goto L5A69;
        }
        ptr2_p = &cps;
        t23 = checksum ^ cps[1];
        checksum = checksum ^ cps[1];
        checksum = cps ^ t23;
        checksum = cps ^ t23;
        checksum = cps ^ t23;
        out_buf = cps[1];
        out_buf[1] = cps;
        out_buf[2]_w = 0;
        t24 = com_send(4, &out_buf);
        com_wait_tx();
        R6 = HI(t24);
L5A69:
        gfx_pos(0, 4);
        if (overflow) {
          gfx_bitmap(DPH1DPL1, c:cB222);
        }
        px = 0;
        while (1) {
          if (px >= 5 /*signed*/) {
            break;
          }
          gfx_pos(py, 4);
          py++;
          py++;
          n1_w = cps_w / n2_w;
          if (n1_w == 0) {
            if (n4 == 0) {
              if (px != 4) goto L5AD4;
            }
          }
          n4 = 1;
          gfx_bitmap(DPH1DPL1, c:(&tab_digits + n1_w * 0x0022));
L5AD4:
          t25 = (cps[1] < n1[1] * n2[1]);
          cps[1] = cps[1] - n1[1] * n2[1];
          cps = cps - HI(n1_w * n2_w) - CY(t25);
          t26 = n2_w /s 0x000A;
          n2 = HI(n2_w /s 0x000A);
          n2[1] = LO(t26);
          px++;
          R6 = HI(t26);
        }
      }
      i = 0;
      while (1) {
        if (i >= 0x3C) {
          break;
        }
        long1_l = 0;
        long1_l = x[&cps_hist + {rlc(cps_draw_pos, i < 0x3C) - rlc(cps_draw_pos, i < 0x3C) - CY((cps_draw_pos & 0x80)),cps_draw_pos} * 2]_w;
        t27 = cps_draw_pos - 1;
        cps_draw_pos--;
        if ((t27 < 0 /*signed*/)) {
          cps_draw_pos = 0x3B;
        }
        t28 = BYTE3(126 * long1_l / scale_max_w);
        t29 = BYTE2(126 * long1_l / scale_max_w);
        t30 = BYTE1(126 * long1_l / scale_max_w);
        long1[3] = LO(126 * long1_l / scale_max_w);
        long1[2] = t30;
        long1[1] = t29;
        long1 = t28;
        C = (long1_l < 126);
        if (long1_l != 126) {
          if (C) goto L5BA1;
          px = 0x7E;
        } else {
L5BA1:
          px = long1[3];
        }
        if (i == 0) {
          px_prev = rlc(px, C) - rlc(px, C) - CY((px & 0x80));
          px_prev[1] = px;
          C = borrow(rlc(px, C), rlc(px, C));
        }
        t31 = px_prev_w >= {rlc(px, C) - rlc(px, C) - CY((px & 0x80)),px};
        C = px_prev_w >= {rlc(px, C) - rlc(px, C) - CY((px & 0x80)),px};
        if (!t31) {
          n4 = px_prev[1];
          DPHDPL = 0x38D0;
          while (1) {
            C = px >= n4 /*signed*/;
            if ((px < n4 /*signed*/)) break;
            pixel_set(DPHDPL, n4, i + 0x43);
            n4++;
          }
        }
        t32 = {rlc(px, C) - rlc(px, C) - CY((px & 0x80)),px} >= px_prev_w;
        C = ({rlc(px, C) - rlc(px, C) - CY((px & 0x80)),px} < px_prev_w);
        if (!t32) {
          n4 = px;
          while (1) {
            t33 = (px_prev_w < {rlc(n4, C) - rlc(n4, C) - CY((n4 & 0x80)),n4});
            C = px_prev_w >= {rlc(n4, C) - rlc(n4, C) - CY((n4 & 0x80)),n4};
            if (t33) break;
            pixel_set(0x38D0, n4, i + 0x43);
            n4++;
          }
        }
        R6 = rlc(px, C) - rlc(px, C) - CY((px & 0x80));
        C = (px < px_prev[1]);
        if (px == px_prev[1]) {
          C = (R6 < px_prev);
          if (R6 == px_prev) {
            pixel_set(0x38D0, px, i + 0x43);
          }
        }
        px_prev = rlc(px, C) - rlc(px, C) - CY((px & 0x80));
        px_prev[1] = px;
        i++;
      }
      gfx_show();
      survey_ready = 0;
      first_block = 0;
    }
    if (survey_second) {
      survey_second = 0;
      if (p_survey_sound != 0) {
        if (p_survey_output != 2) goto L5CB8;
      }
      R6 = p_survey_alarm;
      if (p_survey_alarm_w != 0) {
        t34 = counts_last_l == {R6,p_survey_alarm[1]};
        R6 = counts_last[2];
        if (!t34) {
          if (counts_last_l >= {R6,p_survey_alarm[1]}) {
            text_pos(6, 2);
            print("ALARM");
            if (p_survey_output != 2) {
              if (!remote) {
                sound_on();
                RCAP2L = 0x00F5;
                TR2 = 1;
                alarm_on = 1;
              }
            }
            alarm_ticks = 0x0C;
          }
        }
      }
    }
L5CB8:
    if (alarm_ticks == 0) {
      alarm_ticks = 0x78;
      text_pos(6, 2);
      if (p_survey_sound == 0) {
        print("     ");
        if (alarm_on) {
          sound_off();
          alarm_on = 0;
        }
      }
    }
    if (tick_counts_ready) {
      if (p_survey_sound != 0) {
        if (p_survey_output != 2) {
          if (!remote) {
            if (!first_block) {
              tick_counts_ready = 0;
              if (tick_ring_pos == 0x0A) {
                tick_ring_pos = 0;
              }
              t35 = tick_ring_pos;
              tick_ring_pos++;
              x[&tick_ring + t35 * 2]_w = tick_counts_w;
              long2_l = 0;
              i = 0;
              while (1) {
                if (i >= 0x0B) break;
                t36 = BYTE3(long2_l + x[&tick_ring + i * 2]_w);
                t37 = BYTE2(long2[1]_p + x[&tick_ring + i * 2]_w);
                t38 = HI(long2[2]_w + x[&tick_ring + i * 2]_w);
                long2[3] += x[0x3DCA + i * 2];
                long2[2] = t38;
                long2[1] = t37;
                long2 = t36;
                i++;
              }
              t39 = long2_l;
              slquot(11);
              long2[3] = LO(t39);
              long2[2] = BYTE1(t39);
              long2[1] = BYTE2(t39);
              long2 = BYTE3(t39);
              R6 = long2[2];
              if (long2_l != click_level_w) {
                if (long2_l >= click_level_w /*signed*/) goto L5DB9;
              }
              goto L5EAD;
L5DB9:
              TR2 = 1;
              if ((long2_l < 1000 /*signed*/)) {
                f1_l = float(long2_l);
                f1_l = f1_l *. pitch_slope_l;
                f1_l = f1_l +. pitch_offset_l;
                long1[3] = LO(int(f1_l));
                long1[2] = BYTE1(int(f1_l));
                long1[1] = BYTE2(int(f1_l));
                long1 = BYTE3(int(f1_l));
                R6 = long1[2];
                if (long1_l != 46) {
                  if (long1_l >= 46) {
                    long2_l = 2.903503f;
                    t40 = long2_l;
                    slquot(long1_l);
                    long2[3] = LO(t40);
                    long2[2] = BYTE1(t40);
                    long2[1] = BYTE2(t40);
                    long2 = BYTE3(t40);
                    long2[3] = LO(t40);
                    long2[2] = HI({BYTE1(t40),LO(t40)});
                    long2[1] = BYTE2({BYTE2(t40),BYTE1(t40),LO(t40)} + 0x010000);
                    long2 = BYTE3(t40 + 65536);
                    n3 = HI({BYTE1(t40),LO(t40)});
                    n3[1] = LO(t40);
                    RCAP2L = n3[1];
                    RCAP2H = n3;
                    R6 = HI({BYTE1(t40),LO(t40)});
                    goto L5EB1;
                  }
                }
                TR2 = 0;
                P1.0 = 0;
                goto L5EB1;
              }
              RCAP2L = timer55 - 8;
              R6 = long2[2];
              if (timer55 == 0) {
                timer55 = 7;
              }
              TR2 = 1;
              goto L5EB1;
L5EAD:
              TR2 = 0;
              P1.0 = 0;
            }
          }
        }
      }
    }
L5EB1:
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
  if (alarm_on) {
    sound_off();
    alarm_on = 0;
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

/* 05F56 */
void state_dose_meter(R0)
{
  t1 = range_set(1);
  slave_reset();
  memcpy(0x1C02, 5);
  dose_unit_factor_l = 100f;
  x21BE_l = 0.875f;
  x21C2_l = 1f;
  if (p_dose_output != 1) {
    if (p_dose_output == 2) goto L5FAF;
    if (p_dose_output == 0) {
      screen_title(c:cBA0C, HI(t1));
    }
  } else {
    screen_title(c:cC160, HI(t1));
    goto L5FB8;
L5FAF:
    screen_title(c:cC0DA, HI(t1));
  }
L5FB8:
  t2 = clock_seconds();
  time_now_l = t2;
  t3 = stab_timeout_check();
  if (t3 != 0xB2) {
    next_state_p = 0x540000;
    menu_pos = 1;
    goto_state(&next_state);
  }
  gfx_pos(7, 4);
  gfx_bitmap(DPH1DPL1, c:tab_digits);
  gfx_pos(7, 0x0C);
  gfx_bitmap(DPH1DPL1, c:tab_digits);
  gfx_show();
  text_pos(0x0C, 2);
  print("MEAS");
  clock_on = 1;
  key_flush();
  clock_read();
  text_pos(0, 9);
  sprintf(&text_buf, "TOTAL FROM %2bx:%02bx", t_hour, t_min);
  print(&text_buf);
  dose_total_l = 0;
  decade_prev = 0;
  t4 = slave_hello();
  key = t4;
  slave_cmd(0x4C);
  t5 = slave_read(1);
  t6 = t5 + key;
  key = t5 + key;
  if (t6 != 0) {
    n1_w = 0;
    while (1) {
      if (n1_w >= 0x000A /*signed*/) break;
      gfx_pos(n1[1], 4);
      gfx_bitmap(DPH1DPL1, c:cB1DE);
      n1[1]++;
      if (n1[1] == 0) {
        n1++;
      }
    }
    gfx_pos(1, 4);
    gfx_bitmap(DPH1DPL1, c:cC22F);
    gfx_pos(9, 4);
    gfx_bitmap(DPH1DPL1, c:cB0AC);
    gfx_show();
    sprintf(&msg_buf, "*!%c%c", 0, 1);
    t7 = remote_send4(&msg_buf);
    beep(0x54);
    wait_key({BYTE1(t7),0xB2}, BYTE2(t7));
    goto_state(&next_state);
  }
  dose_period_saved = p_dose_period;
  if (p_dose_average != 0) {
    p_dose_period = 1;
    dose_avg_n = 0;
    i = p_dose_samples;
    while (1) {
      i--;
      x[&dose_avg + i * 4]_l = 0;
      if (i == 0) break;
    }
  }
  i = 0;
  while (1) {
    if (i >= 5) break;
    x[&gm_ring + i * 4]_l = 0;
    i++;
  }
  gm_ring_pos = 0;
  gm_in_use = 0;
  livetime_saved = p_ana_livetime;
  p_ana_livetime = 1;
  if (p_dose_output != 1) {
    if (p_dose_output != 2) {
      C = (i < 5);
      goto L625B;
    }
    rec_end_p = x[{LO(rec_count * 3) + HI(rec_count[1] * 3 + 0x2583),rec_count[1] * 3 + 0x83}]_p;
    if ((x[{LO(rec_count * 3) + HI(rec_count[1] * 3 + 0x2583),rec_count[1] * 3 + 0x83} + 1]_w < 0xFDE7)) {
      EX1 = 0;
      header_store(0x44);
      x[{LO(rec_count * 3) + HI(rec_count[1] * 3 + 0x2586),rec_count[1] * 3 + 0x86}]_p = rec_end_p;
      t8 = rec_count[1] + 1;
      rec_count[1]++;
      if (t8 == 0) {
        rec_count++;
      }
      t9 = carry(dose_bytes[1], 0x15);
      dose_bytes[1] += 0x15;
      t10 = carry(dose_bytes, 0);
      dose_bytes += CY(t9);
      storing = 1;
      EX1 = 1;
      C = t10;
      goto L625B;
    }
    storing = 0;
    text_pos(6, 2);
    print("MF");
    gfx_pos(0, 0);
    gfx_bitmap(DPH1DPL1, c:cBA0C);
    gfx_show();
    beep(0x42);
    goto L625B;
  }
  com_on();
  header_build(0, 0x44);
  com_send(0x002F, &out_buf);
  com_wait_tx();
L625B:
  ana_time_saved_w = p_ana_time_w;
  y_scale = 0;
  p_ana_time_w = 2;
  t11 = dac_write(0x2113, gain);
  first_block = 1;
  slave_started = 0;
  slave_first_done = 0;
  ana_running = 1;
  second_flag = 0;
  R6 = HI(t11);
  while (1) {
    key = 0;
    while (1) {
      if (slave_started) break;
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
        n1_w = 0;
        while (1) {
          if (n1_w >= 0x000A /*signed*/) break;
          gfx_pos(n1[1], 4);
          gfx_bitmap(DPH1DPL1, c:cB1DE);
          n1[1]++;
          if (n1[1] == 0) {
            n1++;
          }
        }
        gfx_pos(1, 4);
        gfx_bitmap(DPH1DPL1, c:cC22F);
        gfx_pos(9, 4);
        gfx_bitmap(DPH1DPL1, c:cB0AC);
        gfx_show();
        key_flush();
        IE1 = 0;
        EX1 = 1;
        p_ana_time_w = ana_time_saved_w;
        p_dose_period = dose_period_saved;
        sprintf(&msg_buf, "*!%c%c", 0, 1);
        t12 = remote_send4(&msg_buf);
        com_off();
        beep(0x54);
        p_ana_livetime = livetime_saved;
        wait_key({BYTE1(t12),0xB2}, BYTE2(t12));
        t13 = goto_state(&next_state);
        R6 = HI(t13);
        goto L6FF2;
      }
      if (first_block) {
        first_block = 0;
        dose_n = 0;
        overload = 0;
        pulses_base_l = pulses_total_l;
        dose_sum_l = 0;
        R6 = pulses_total[2];
      } else {
        f_dose_l = 0;
        block_counts_l = 0;
        n1_w = 2;
        while (1) {
          if (n1_w >= 5 /*signed*/) break;
          block_counts_l += x[&slave_spectrum + n1_w * 2]_w;
          n1[1]++;
          if (n1[1] == 0) {
            n1++;
          }
        }
        n1_w = 5;
        while (1) {
          if (n1_w >= 0x00FF /*signed*/) {
            break;
          }
          block_counts_l += x[&slave_spectrum + n1_w * 2]_w;
          long2_l = x[&slave_spectrum + n1_w * 2]_w;
          if (p_dose_unit == 2) {
            long2[3] = x[0x2212 + n1_w * 2] * c[tab_dose_weight_sv + 1 + n1_w * 2];
            long2[2] = BYTE1({long2,long2[1],x[&slave_spectrum + n1_w * 2],x[0x2212 + n1_w * 2]} * c[&tab_dose_weight_sv + n1_w * 2]_w);
            t14 = BYTE3({long2,long2[1],x[&slave_spectrum + n1_w * 2],x[0x2212 + n1_w * 2]} * c[&tab_dose_weight_sv + n1_w * 2]_w);
            long2[1] = BYTE2({long2,long2[1],x[&slave_spectrum + n1_w * 2],x[0x2212 + n1_w * 2]} * c[&tab_dose_weight_sv + n1_w * 2]_w);
            long2 = t14;
          } else {
            t15 = BYTE3(long2_l * c[&tab_dose_weight + n1_w * 2]_w);
            t16 = BYTE2(long2_l * c[&tab_dose_weight + n1_w * 2]_w);
            t17 = BYTE1(long2_l * c[&tab_dose_weight + n1_w * 2]_w);
            long2[3] = long2[3] * c[tab_dose_weight + 1 + n1_w * 2];
            long2[2] = t17;
            long2[1] = t16;
            long2 = t15;
          }
          f_dose_l = f_dose_l +. float(long2_l);
          n1[1]++;
          if (n1[1] == 0) {
            n1++;
          }
        }
        if (p_dose_unit == 2) {
          f_dose_l = f_dose_l *. x[&dose_unit_factor + p_dose_unit * 4]_l;
          f_dose_l = f_dose_l *. 3.6f;
        } else {
          f_dose_l = f_dose_l *. (x[&dose_unit_factor + p_dose_unit * 4]_l *. p_nai_dose_l);
          f_dose_l = f_dose_l /. 100f;
        }
        f_dose_l = f_dose_l /. float(dead_time_w);
        pileup_l = float(block_counts_l);
        pileup_l = pileup_l *. 1.5e-05f;
        pileup_l = 1f -. pileup_l;
        f_dose_l = f_dose_l *. pileup_l;
        f_dose_l = f_dose_l *. float(p_dose_factor);
        f_dose_l = f_dose_l /. 100f;
        f_dose_l = f_dose_l *. float(tab_cal_nai_percent_w);
        f_dose_l = f_dose_l /. 100f;
        nai_rate_l = f_dose_l;
        text_pos(0, 7);
        print("          ");
        x[&gm_ring + gm_ring_pos * 4]_l = pulses_total_l - pulses_base_l;
        gm_ring_pos++;
        gm_ring_pos = gm_ring_pos & 3;
        pulses_base_l = pulses_total_l;
        gm_cps_l = 0;
        i = 0;
        while (1) {
          if (i >= 5) break;
          gm_cps_l = gm_cps_l +. float(x[&gm_ring + i * 4]_l);
          i++;
        }
        gm_cps_l = gm_cps_l /. 5f;
        if ((gm_cps | gm_cps[1] | gm_cps[2] | gm_cps[3]) == 0) {
          f_dose_l = 0;
        } else {
          f_dose_l = gm_cps_l *. p_gm_c3_l *. gm_cps_l *. gm_cps_l;
          f_dose_l = f_dose_l +. gm_cps_l *. p_gm_c2_l *. gm_cps_l;
          f_dose_l = f_dose_l +. gm_cps_l *. p_gm_c1_l;
          f_dose_l = f_dose_l +. p_gm_c0_l;
          if ((f_dose_l < 0 /*float*/)) {
            f_dose_l = 0;
          }
        }
        f_dose_l = f_dose_l *. (x[&dose_unit_factor + p_dose_unit * 4]_l *. float(p_dose_factor));
        f_dose_l = f_dose_l /. 100f;
        f_dose_l = f_dose_l /. 100f;
        f_dose_l = f_dose_l *. float(tab_cal_gm_percent_w);
        gm_rate_l = f_dose_l;
        if (gm_in_use == 0) {
          if ((dead_time_w < 0x012C)) {
            gm_in_use = 1;
            beep(0x57);
          }
        } else {
          if ((0x0190 < dead_time_w)) {
            gm_in_use = 0;
            beep(0x57);
          }
        }
        text_pos(0x0C, 3);
        if (gm_in_use != 0) {
          f_dose_l = gm_rate_l;
          print("GM  ");
          if (f_dose_l /. x[&dose_unit_factor + p_dose_unit * 4]_l != 1e+08f) {
            if (f_dose_l /. x[&dose_unit_factor + p_dose_unit * 4]_l >= 1e+08f /*float*/) {
              overload = 1;
              text_pos(0, 6);
              print(" GM DETECTOR");
            }
          }
          if (f_dose_l != 0) goto L6964;
          overload = 1;
          f_dose_l = nai_rate_l;
          text_pos(0x0C, 3);
          print("noGM");
          text_pos(0, 6);
          print("NaI DETECTOR");
          goto L6964;
        }
        f_dose_l = nai_rate_l;
        print(" NaI");
L6964:
        t18 = BYTE1(dose_sum_l +. f_dose_l);
        dose_sum_l = dose_sum_l +. f_dose_l;
        dose_n++;
        if (dose_n != p_dose_period) {
          R6 = t18;
        } else {
          dose_total_l = dose_total_l +. dose_sum_l;
          dose_sum_l = dose_sum_l /. float(p_dose_period);
          dose_rate_l = dose_sum_l;
          dose_sum_l = 0;
          if (p_dose_average != 0) {
            x[&dose_avg + y_scale * 4]_l = dose_rate_l;
            y_scale++;
            if (y_scale == p_dose_samples) {
              y_scale = 0;
            }
            f3_l = 0;
            j = 0;
            while (1) {
              if (j >= p_dose_samples) break;
              f3_l = f3_l +. x[&dose_avg + j * 4]_l;
              j++;
            }
            t19 = dose_avg_n + 1;
            dose_avg_n++;
            if ((p_dose_samples < t19)) {
              dose_avg_n = p_dose_samples;
            }
            f3_l = f3_l /. float(dose_avg_n);
            goto L6A84;
          }
          f3_l = dose_rate_l;
L6A84:
          j = 0;
          f1_l = f3_l;
          while (1) {
            if ((f1_l < 0.3f /*float*/)) break;
            j++;
            f1_l = f1_l /. 10f;
          }
          if (f1_l != 0.2f) {
            if (f1_l >= 0.2f /*float*/) {
              if (decade_prev - j == 1) {
                j = decade_prev;
              }
            }
          }
          decade_prev = j;
          if (j != 0) {
            i = (j - 1) / 3;
            n4 = (j - 1) % 3;
            n4 = 0x32 - n4;
          } else {
            i = 0;
            n4 = 0x30;
          }
          f1_l = f3_l;
          j = 0;
          while (1) {
            if (j >= i) break;
            f1_l = f1_l /. 1000f;
            j++;
          }
          dose_fmt_digits = n4;
          text_pos(0, 7);
          if (overload) {
            print("  OVERLOAD");
            text_pos(0x0B, 0x0C);
            print("OVLD");
            memcpy(0x2402, 5);
          } else {
            print("                ");
            text_pos(0, 6);
            print("                ");
            sprintf(&text_buf, &dose_fmt, f1, f1[1], f1[2], f1[3]);
          }
          overload = 0;
          px = 0;
          while (1) {
            if (px >= 4 /*signed*/) break;
            gfx_pos(px * 2 + 1, 4);
            j = x[{rlc(px, C) - rlc(px, C) - CY((px & 0x80)),0x17} + (px + 0x2400)];
            n1_w = 0x0154;
            if (j == 0x2E) {
              n1_w = 0x0176;
            }
            if ((0x2F < j)) {
              if ((j < 0x3A)) {
                n1_w = j - 48;
                n1_w = {HI(j - 48),n1[1]} * 0x0022;
              }
            }
            gfx_bitmap(DPH1DPL1, c:(&tab_digits + n1_w));
            px++;
          }
          text_pos(0x0B, 5);
          if (p_dose_unit != 1) {
            if (p_dose_unit == 2) goto L6C76;
            if (p_dose_unit == 0) {
              print(c:(LO(i * 6) + 0xD300 + {HI(i * 6),0xC4}));
            }
          } else {
            print(c:(LO(i * 6) + 0xD300 + {HI(i * 6),0xF4}));
            goto L6C89;
L6C76:
            print(c:(LO(i * 6) + 0xD300 + {HI(i * 6),0xDC}));
          }
L6C89:
          if (p_dose_output != 1) {
            if (p_dose_output != 2) {
              goto L6E4F;
            }
            if (!storing) {
              goto L6E4F;
            }
            if ((rec_addr_w < 0xFFFB)) {
              ptr2_p = &dose_rate;
              rec_addr_w = rec_addr_w;
              bank0_write(*[ptr2_p], ?(), ?());
              rec_addr_w = rec_addr_w;
              bank0_write(*[ptr2_p + 1], ?(), ?());
              rec_addr_w = rec_addr_w;
              bank0_write(*[ptr2_p + 2], ?(), ?());
              rec_addr_w = rec_addr_w;
              bank0_write(*[ptr2_p + 3], ?(), ?());
              x[{LO(rec_count * 3) + HI(rec_count[1] * 3 + 0x2583),rec_count[1] * 3 + 0x83}]_p = rec_end_p;
              t20 = carry(dose_bytes[1], 4);
              dose_bytes[1] += 4;
              dose_bytes += CY(t20);
              goto L6E4F;
            }
            storing = 0;
            text_pos(6, 2);
            print("MF");
            gfx_pos(0, 0);
            gfx_bitmap(DPH1DPL1, c:cBA0C);
            gfx_show();
            beep(0x42);
            goto L6E4F;
          }
          ptr2_p = &dose_rate;
          t21 = checksum ^ dose_rate;
          checksum = checksum ^ dose_rate;
          checksum = dose_rate[1] ^ t21;
          checksum = dose_rate[2] ^ (dose_rate[1] ^ t21);
          checksum = dose_rate[3] ^ (dose_rate[2] ^ (dose_rate[1] ^ t21));
          out_buf_l = dose_rate_l;
          com_send(4, &out_buf);
          com_wait_tx();
L6E4F:
          f1_l = dose_total_l /. 3600f;
          f2_l = f1_l;
          j = 0;
          while (1) {
            if ((f1_l < 0.3f /*float*/)) break;
            j++;
            f1_l = f1_l /. 10f;
          }
          if (j != 0) {
            i = (j - 1) / 3;
            n4 = (j - 1) % 3;
            n4 = 0x32 - n4;
          } else {
            i = 0;
            n4 = 0x32;
          }
          j = 0;
          while (1) {
            if (j >= i) break;
            f2_l = f2_l /. 1000f;
            j++;
          }
          dose_fmt_digits = n4;
          t22 = sprintf(&text_buf, &dose_fmt, f2, f2[1], f2[2], f2[3]);
          px = 0;
          R6 = HI(t22);
          while (1) {
            if (px >= 4 /*signed*/) break;
            gfx_pos(px * 2 + 1, 0x0C);
            j = x[{rlc(px, C) - rlc(px, C) - CY((px & 0x80)),0x17} + (px + 0x2400)];
            n1_w = 0x0154;
            R6 = rlc(px, C) - rlc(px, C) - CY((px & 0x80));
            if (j == 0x2E) {
              n1_w = 0x0176;
            }
            if ((0x2F < j)) {
              if ((j < 0x3A)) {
                n1_w = j - 48;
                n1 = HI({HI(j - 48),n1[1]} * 0x0022);
                t23 = HI({HI(j - 48),n1[1]} * 0x0022);
                n1[1] = n1[1] * 0x22;
                R6 = t23;
              }
            }
            gfx_bitmap(DPH1DPL1, c:(&tab_digits + n1_w));
            px++;
          }
          gfx_show();
          text_pos(0x0B, 0x0D);
          if (p_dose_unit != 1) {
            if (p_dose_unit == 2) goto L6FDA;
            if (p_dose_unit == 0) {
              print(c:(LO(i * 4) + 0xD400 + {HI(i * 4),0x0C}));
            }
          } else {
            print(c:(LO(i * 4) + 0xD400 + {HI(i * 4),0x2C}));
            goto L6FED;
L6FDA:
            print(c:(LO(i * 4) + 0xD400 + {HI(i * 4),0x1C}));
          }
L6FED:
          dose_n = 0;
        }
      }
L6FF2:
      A = p_dose_alarm;
      if (p_dose_alarm == 0) {
        A = p_dose_alarm[1];
      }
      if (A != 0) {
        if (p_dose_unit != 1) {
          if (p_dose_unit == 2) goto L702E;
          if (p_dose_unit == 0) {
            long1[3] = LO(int(dose_rate_l /. 10000f));
            long1[2] = BYTE1(int(dose_rate_l /. 10000f));
            long1[1] = BYTE2(int(dose_rate_l /. 10000f));
            long1 = BYTE3(int(dose_rate_l /. 10000f));
          }
        } else {
L702E:
          long1[3] = LO(int(dose_rate_l /. 100f));
          long1[2] = BYTE1(int(dose_rate_l /. 100f));
          long1[1] = BYTE2(int(dose_rate_l /. 100f));
          long1 = BYTE3(int(dose_rate_l /. 100f));
        }
        R6 = p_dose_alarm;
        if (p_dose_alarm_w != long1_l) {
          if (p_dose_alarm_w >= long1_l) goto L7095;
        }
        text_pos(6, 7);
        print("ALARM");
        if (p_dose_output != 1) {
          if (!remote) {
            sound_on();
            RCAP2L = 0x00F5;
            TR2 = 1;
            alarm_on = 1;
          }
        }
        timer55 = 0x0C;
      }
L7095:
      while (1) {
        if (second_flag) break;
        if (key_count != 0) {
          t24 = key_get();
          key = t24;
          if (key == 0xB2) {
            if (alarm_on) {
              sound_off();
            }
            alarm_on = 0;
            ana_running = 0;
            break;
          }
          key = 0;
        }
        if (timer55 != 0) continue;
        timer55 = 0x78;
        A = p_dose_alarm;
        if (p_dose_alarm == 0) {
          A = p_dose_alarm[1];
        }
        if (A == 0) continue;
        text_pos(6, 7);
        print("     ");
        if (!alarm_on) continue;
        sound_off();
        alarm_on = 0;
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
  p_ana_time_w = ana_time_saved_w;
  p_dose_period = dose_period_saved;
  p_ana_livetime = livetime_saved;
  wait_key({R6,0xB2}, 2);
  goto_state(&next_state);
}

/* 071D3 */
void state_stabilization(R6)
{
  stab_seconds_w = 0;
  stab_ok = 0;
  gfx_pos(0, 0);
  screen_title(c:cB986, R6);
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
  stab_report = 0;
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
        stab_report = 1;
        break;
      }
    }
    if (key == 0xB2) break;
    if (key == 0x32) break;
  }
  lcd_clear_text();
  range_set(p_range);
  slave_reset();
  livetime_saved = p_ana_livetime;
  p_ana_livetime = 1;
  gain_saved = gain;
  gain_f_saved_l = gain_f_l;
  gain = 0x7F;
  gain_f_l = 127f;
  dac_write(0x1CD3, 0x7F);
  ana_time_saved_w = p_ana_time_w;
  p_ana_time_w = 8;
  stab_left = 0xC8;
  stab_goal_w = 0x00C8 / 8;
  stab_goal_w = stab_counts_w / (0x00C8 / 8);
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
    menu_pos = 1;
    goto_state(&next_state);
  }
  text_pos(0, 4);
  print("  STABILIZATION ");
  text_pos(0, 6);
  print("   IN PROGRESS  ");
  key = 0;
  key_flush();
  first_block = 1;
  second_flag = 0;
  seconds_w = 0;
  slave_first_done = 0;
  slave_started = 0;
  ana_running = 1;
  while (1) {
    if (!slave_started) continue;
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
        menu_pos = 1;
        goto_state(&next_state);
      }
      if (first_block) {
        first_block = 0;
        top_count_w = 0;
        spectrum_clear();
      } else {
        n1_w = 0x0014;
        while (1) {
          if (n1_w >= 0x00FF /*signed*/) break;
          x[n1_w * 2 + 5]_w = x[n1_w * 2 + 5]_w + {x[0x2212 + n1_w * 2],x[&slave_spectrum + n1_w * 2]};
          if ((top_count_w < x[n1_w * 2 + 5]_w)) {
            top_count_w = x[n1_w * 2 + 5]_w;
            top_ch_w = n1_w;
          }
          n1[1]++;
          if (n1[1] == 0) {
            n1++;
          }
        }
      }
      t11 = stab_seconds[1] + 1;
      stab_seconds[1]++;
      if (t11 == 0) {
        stab_seconds++;
      }
      text_pos(2, 8);
      sprintf(&text_buf, "TIMEOUT%4u s", stab_seconds_w);
      print(&text_buf);
      while (1) {
        if (second_flag) goto L758B;
        if (key_count != 0) {
          t12 = key_get();
          key = t12;
          sprintf(&msg_buf, "*C%c%c", 0, key);
          remote_send4(&msg_buf);
          key_flush();
          ana_running = 0;
          slave_first_done = 0;
          goto L758B;
        }
        if ((stab_goal_w < top_count_w)) break;
        if (stab_left == 0) break;
      }
      text_pos(2, 8);
      print("COMPUTING ...");
      ana_running = 0;
      slave_first_done = 0;
L758B:
      second_flag = 0;
    }
    key_flush();
    IE1 = 0;
    EX1 = 1;
    if (seconds_lo == p_ana_time[1]) {
      if (seconds == p_ana_time) {
        if ((top_count_w < stab_goal_w)) goto L75C2;
      }
    }
    if (key == 0) {
      if (stab_left != 0) goto L7630;
    }
L75C2:
    lcd_clear_text();
    text_pos(0, 5);
    print(c:cACF2);
    text_pos(0, 0x0E);
    print("LONG PRESS DOWN   TO CONTINUE   ");
    sprintf(&msg_buf, "*!%c%c", 0, 5);
    t13 = remote_send4(&msg_buf);
    beep(0x54);
    wait_key({BYTE1(t13),0xB2}, BYTE2(t13));
    slave_cmd(0x53);
    stab_restore();
    menu_pos = 1;
    goto_state(&next_state);
    goto L7802;
L7630:
    far_call(1);
    if (stab_report) {
      com_on();
      sprintf(&text_buf, "%4bu", gain);
      com_send(4, &text_buf);
      com_wait_tx();
      com_off();
    }
    stab_gain_before_l = gain_f_l;
    stab_ch_before_l = this_ch_l;
    t14 = gain_adjust();
    if (t14 != 0) {
      lcd_clear_text();
      lcd_clear_text();
      text_pos(0, 4);
      print(c:cAEED);
      sprintf(&msg_buf, "*!%c%c", 0, 4);
      beep(0x54);
      remote_send4(&msg_buf);
      break;
    }
    if (stab_report) {
      sprintf(&out_buf, "%6u", x[top_ch_w * 2 + 3]_w);
      sprintf(&x1D0B, "%6u", x[top_ch_w * 2 + 5]_w);
      sprintf(&x1D11, "%6u", x[top_ch_w * 2 + 7]_w);
      sprintf(&x1D17, "%7.2f", this_ch_l);
      sprintf(&x1D1E, "%6.2f", this_fwhm_l);
      sprintf(&x1D24, "%4bu", gain);
      memcpy(0x1D02, 5);
      com_on();
      com_send(0x0025, &out_buf);
      com_wait_tx();
      com_off();
    }
L7802:
    if (!stab_report) {
      win_half_l = 0.5f;
      if (p_range == 0) {
        win_half_l = 1f;
      }
      t15 = win_half_l;
      t16 = fabs(stab_ch_before_l -. f_target_l);
      if ((t16 < t15 /*float*/)) {
        t17 = abs_int({BYTE1(int(this_fwhm_l -. stab_fwhm_l)),LO(int(this_fwhm_l -. stab_fwhm_l))});
        width_error_l = float(t17);
        if ((width_error_l < 0.3f /*float*/)) {
          stab_ok = 1;
          break;
        }
        stab_left = 0xC8;
        t18 = fwhm_average(this_fwhm_l);
        stab_fwhm_l = t18;
        goto L78A1;
      }
      stab_left = 0xC8;
      goto L78A1;
    }
    stab_left = 0xC8;
L78A1:
    p_ana_time_w = 0x00C8;
    stab_goal_w = 0x00C8 / p_ana_time_w;
    stab_goal_w = stab_counts_w / (0x00C8 / p_ana_time_w);
    slave_started = 0;
    first_block = 1;
    ana_running = 1;
    if (key != 0) break;
  }
  if (stab_ok) {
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
    gain_saved = gain;
    gain_f_saved_l = gain_f_l;
    t20 = clock_seconds();
    stab_time_l = t20;
    goto L7A54;
  }
  menu_pos = 1;
L7A54:
  slave_cmd(0x53);
  text_pos(0, 0x0E);
  print("LONG PRESS DOWN   TO CONTINUE   ");
  t21 = stab_restore();
  key_flush();
  wait_key({BYTE1(t21),0xB2}, BYTE2(t21));
  goto_state(&next_state);
}

/* 07A7E */
void state_remote(R6)
{
  screen_title(c:cBDB6, R6);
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
          rx_commands = 1;
          break;
        }
      }
      if (key_count == 0) continue;
      t2 = key_get();
      key = t2;
      if (key == 0x33) break;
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

/* 07B5F  called from 7D3E 816A */
R5R6 memory_page()
{
  n3_w = x[{LO(rec_count * 3) + HI(rec_count[1] * 3 + 0x2583),rec_count[1] * 3 + 0x83} + 1]_w;
  text_pos(3, 3);
  print("STORED");
  if (n3_w == 0) {
    text_pos(n3[1] | n3, 5);
    print("MEMORY IS EMPTY");
  } else {
    text_pos(0, 5);
    print("SAMPLES");
    text_pos(8, 5);
    sprintf_dst[3]_p = "%5u";
    A = survey_bytes[1] + dose_bytes[1];
    R0 = 2;
    R6 = HI(survey_bytes_w + dose_bytes_w);
    while (1) {
      t1 = R0 - 1 != 0;
      A = LO(R6A >> 1);
      R0 = R0 - 1;
      R6 = R6 >> 1;
      if (!t1) break;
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
  if ((0xFFF5 < n3_w)) {
    memcpy(0x2402, 5);
  } else {
    sprintf_dst[3]_p = "%5u or";
    A = 0xFF - n3[1];
    R0 = 2;
    R6 = HI(0xFFFF - n3_w);
    while (1) {
      t2 = R0 - 1 != 0;
      A = LO(R6A >> 1);
      R0 = R0 - 1;
      R6 = R6 >> 1;
      if (!t2) break;
    }
    sprintf(&text_buf, R6A - 21);
  }
  print(&text_buf);
  text_pos(0, 0x0B);
  print("SPECTRA");
  text_pos(9, 0x0B);
  t3 = sprintf(&text_buf, "%4u", (0xFFFF - n3_w) / 0x0217);
  print(&text_buf);
  text_pos(0, 0x0E);
  print("LONG PRESS DOWN   TO CONTINUE   ");
  return {R4,0x0E,HI(t3),0};
}

/* 07D35 */
void state_status(R6)
{
  screen_title(c:cBA92, R6);
  t1 = memory_page();
  key = 0;
  wait_key({BYTE1(t1),0xB2}, BYTE2(t1));
  goto_state(&next_state);
}

/* 07D53 */
void state_dump(R6)
{
  screen_title(c:cBA92, R6);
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
      A = rec_count[1];
    }
    if (A != 0) {
      com_on();
      rec_read_p = 0x000000;
      n1_w = 1;
      while (1) {
        if ((rec_count_w < n1_w)) {
          break;
        }
        checksum = 0;
        memcpy(0x1D02, 5);
        word1_w = x[{LO(n1 * 3) + HI(n1[1] * 3 + 0x2583),n1[1] * 3 + 0x83} + 1]_w - x[{LO(n1 * 3) + HI(n1[1] * 3 + 0x2580),n1[1] * 3 + 0x80} + 1]_w;
        t5 = carry(word1[1], 0x1B);
        word1[1] += 0x1B;
        word1 += CY(t5);
        ptr2_p = &word1;
        x1D09 = word1[1];
        t6 = checksum ^ word1[1];
        checksum = checksum ^ word1[1];
        x1D0A = word1;
        checksum = word1 ^ t6;
        rec_read_p[1]_w = rec_read_p[1]_w;
        t7 = bank0_read(?(), ?());
        key = t7;
        if (t7 != 0x44) {
          if (t7 != 0x53) {
            if (t7 != 0x41) {
              goto L8033;
            }
            header_from_store(key);
            n2_w = 0x002F;
            while (1) {
              if (n2_w >= 0x022F /*signed*/) break;
              rec_read_p[1]_w = rec_read_p[1]_w;
              t8 = bank0_read(?(), ?());
              x[&out_buf + n2_w] = t8;
              checksum = checksum ^ x[&out_buf + n2_w];
              n2[1]++;
              if (n2[1] == 0) {
                n2++;
              }
            }
            out_checksum = checksum;
            com_send(0x0230, &out_buf);
            com_wait_tx();
            goto L8033;
          }
        }
        header_from_store(key);
        com_send(0x002F, &out_buf);
        com_wait_tx();
        while (1) {
          if (rec_read_p[1]_w >= x[{LO(n1 * 3) + HI(n1[1] * 3 + 0x2583),n1[1] * 3 + 0x83} + 1]_w) break;
          rec_read_p[1]_w = rec_read_p[1]_w;
          t9 = bank0_read(?(), ?());
          out_buf = t9;
          checksum = checksum ^ out_buf;
          com_send(1, &out_buf);
          com_wait_tx();
        }
        out_buf = checksum;
        com_send(1, &out_buf);
        com_wait_tx();
L8033:
        n1[1]++;
        if (n1[1] == 0) {
          n1++;
        }
      }
      com_off();
    }
    t10 = goto_state(&next_state);
    R5 = BYTE2(t10);
    R6 = BYTE1(t10);
  }
}

/* 0804E */
void state_erase(R6)
{
  screen_title(c:cBA92, R6);
  text_pos(0, 4);
  print("TO ERASE MEMORY ");
  text_pos(0, 6);
  print(c:cADFA);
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
    if (i == 3) break;
  }
  rec_end = i ^ 3;
  rec_addr = i ^ 3;
  rec_addr[1] = i ^ 3;
  rec_read_p = 0x000000;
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

/* 0817F */
void state_cal_clock(R6)
{
  screen_title(c:cBCAA, R6);
  text_pos(4, 4);
  print("DD-MM-YY");
  text_pos(4, 0x0A);
  print("HH:MM:SS");
  rtc_control = 0x40;
  last_sec = rtc_sec - 1;
  rtc_control = 0;
  i = 5;
  n4 = LO(i * 9);
  px = c[{LO(i * 9) * 2 - LO(i * 9) * 2 - CY((LO(i * 9) & 0x80)),0x10} + (LO(i * 9) + 0xD300)] - 1;
  py = c[{LO(i * 9) * 2 - LO(i * 9) * 2 - CY((LO(i * 9) & 0x80)),0x11} + (LO(i * 9) + 0xD300)];
  t1 = {LO(i * 9) * 2 - LO(i * 9) * 2 - CY((LO(i * 9) & 0x80)),0x11} + (LO(i * 9) + 0xD300);
  gfx_pos(px, c[{LO(i * 9) * 2 - LO(i * 9) * 2 - CY((LO(i * 9) & 0x80)),0x11} + (LO(i * 9) + 0xD300)]);
  gfx_row(t1, DPH1DPL1, 3);
  j = 1;
  while (1) {
    if ((c[{rlc(n4, C) - rlc(n4, C) - CY((n4 & 0x80)),0x12} + (n4 + 0xD300)] < j)) break;
    gfx_row({rlc(n4, C) - rlc(n4, C) - CY((n4 & 0x80)),0x12} + (n4 + 0xD300), DPH1DPL1, 0xFF);
    j++;
  }
  gfx_show();
  while (1) {
    key = 0;
    if (key_count != 0) {
      t2 = key_get();
      key = t2;
      if (t2 != 0x11) {
        if (t2 == 0x12) goto L828A;
        if (t2 == 0x13) goto L828A;
        if (t2 == 0x30) {
          goto L82D3;
        }
        if (t2 == 0x31) {
          goto L82E5;
        }
        if (t2 == 0x32) {
          goto L82F7;
        }
        if (t2 == 0x33) {
          goto L83AA;
        }
        if (t2 == 0x10) goto L8257;
      } else {
L8257:
        gfx_pos(px, py);
        j = 0;
        while (1) {
          if ((c[{rlc(n4, C) - rlc(n4, C) - CY((n4 & 0x80)),0x12} + (n4 + 0xD300)] < j)) break;
          gfx_row({rlc(n4, C) - rlc(n4, C) - CY((n4 & 0x80)),0x12} + (n4 + 0xD300), DPH1DPL1, 0);
          j++;
        }
        gfx_show();
        goto L844D;
L828A:
        text_pos(px + 1, py);
        print("  ");
        if (i == 5) {
          if (key == 0x13) {
            rtc_control = 0xC0;
            if ((0x30 < rtc_sec)) {
              rtc_sec = 0x59;
              last_sec = 0x59;
            } else {
              rtc_sec = 0;
            }
            rtc_control = 0;
            goto L844D;
L82D3:
            if ((0 < i)) {
              i--;
            } else {
              i = 5;
              goto L844D;
L82E5:
              if ((i < 5)) {
                i++;
              } else {
                i = 0;
                goto L844D;
L82F7:
                if (i != 5) {
                  rtc_control = 0xC0;
                  t3 = table_ptr(0, c:(0xD313 + {rlc(n4, carry(t2 - 19, 0xE3)) - rlc(n4, carry(t2 - 19, 0xE3)) - CY((n4 & 0x80)),n4}));
                  ptr1 = BYTE2(t3);
                  ptr1[1] = BYTE1(t3);
                  ptr1[2] = LO(t3);
                  *(t3) = *[t3] - c[{rlc(n4, C) - rlc(n4, C) - CY((n4 & 0x80)),0x18} + (n4 + 0xD300)];
                  bcd_digit = *[t3] & 0x0F;
                  C = 9 >= (*[t3] & 0x0F);
                  R7 = *[t3];
                  if ((9 < (*[t3] & 0x0F))) {
                    add_byte_at(ptr1_p, 0xFA);
                  }
                  R6 = c[{rlc(n4, C) - rlc(n4, C) - CY((n4 & 0x80)),0x16} + (n4 + 0xD300)];
                  if (c[{rlc(n4, C) - rlc(n4, C) - CY((n4 & 0x80)),0x16} + (n4 + 0xD300)] >= R7) {
                    if (R7 >= c[{rlc(n4, C) - rlc(n4, C) - CY((n4 & 0x80)),0x17} + (n4 + 0xD300)]) goto L839C;
                  }
                  *(ptr1_p) = R6;
L839C:
                  rtc_control = 0;
                }
                last_sec = 0x59;
                goto L844D;
L83AA:
                if (i != 5) {
                  rtc_control = 0xC0;
                  t4 = table_ptr(0, c:(0xD313 + {rlc(n4, carry(t2 - 19, 0xE3)) - rlc(n4, carry(t2 - 19, 0xE3)) - CY((n4 & 0x80)),n4}));
                  ptr1 = BYTE2(t4);
                  ptr1[1] = BYTE1(t4);
                  ptr1[2] = LO(t4);
                  add_byte_at(t4, c[{rlc(n4, C) - rlc(n4, C) - CY((n4 & 0x80)),0x18} + (n4 + 0xD300)]);
                  bcd_digit = *[t4] & 0x0F;
                  C = 9 >= (*[t4] & 0x0F);
                  R7 = *[t4];
                  if ((9 < (*[t4] & 0x0F))) {
                    add_byte_at(ptr1_p, 6);
                  }
                  if ((c[{rlc(n4, C) - rlc(n4, C) - CY((n4 & 0x80)),0x16} + (n4 + 0xD300)] < R7)) {
                    *(ptr1_p) = c[{rlc(n4, C) - rlc(n4, C) - CY((n4 & 0x80)),0x17} + (n4 + 0xD300)];
                  }
                  rtc_control = 0;
                }
                last_sec = 0x59;
              }
            }
          }
        }
      }
L844D:
      if (key != 0x30) {
        if (key != 0x31) goto L84B7;
      }
      n4 = LO(i * 9);
      px = c[{LO(i * 9) * 2 - LO(i * 9) * 2 - CY((LO(i * 9) & 0x80)),0x10} + (LO(i * 9) + 0xD300)] - 1;
      py = c[{LO(i * 9) * 2 - LO(i * 9) * 2 - CY((LO(i * 9) & 0x80)),0x11} + (LO(i * 9) + 0xD300)];
      t5 = {LO(i * 9) * 2 - LO(i * 9) * 2 - CY((LO(i * 9) & 0x80)),0x11} + (LO(i * 9) + 0xD300);
      gfx_pos(px, c[{LO(i * 9) * 2 - LO(i * 9) * 2 - CY((LO(i * 9) & 0x80)),0x11} + (LO(i * 9) + 0xD300)]);
      gfx_row(t5, DPH1DPL1, 3);
      j = 1;
      while (1) {
        if ((c[{rlc(n4, C) - rlc(n4, C) - CY((n4 & 0x80)),0x12} + (n4 + 0xD300)] < j)) break;
        gfx_row({rlc(n4, C) - rlc(n4, C) - CY((n4 & 0x80)),0x12} + (n4 + 0xD300), DPH1DPL1, 0xFF);
        j++;
      }
      gfx_show();
L84B7:
      sprintf(&msg_buf, "*C%c%c", 0, key);
      remote_send4(&msg_buf);
    }
    rtc_control = 0x40;
    if (last_sec != rtc_sec) {
      text_pos(4, 6);
      sprintf(&text_buf, "%02bx-%02bx-%02bx", rtc_date, rtc_month, rtc_year);
      print(&text_buf);
      text_pos(4, 0x0C);
      sprintf(&text_buf, "%02bx:%02bx:%02bx", rtc_hour, rtc_min, rtc_sec);
      print(&text_buf);
      last_sec = rtc_sec;
    }
    rtc_control = 0;
    if (key == 0xB2) break;
  }
  state_msg = x1F4E;
  goto_state(&next_state);
}

/* 08599  clear the screen, draw a title bitmap and the battery  called from 1E0A 268C 2D5B 33B7 35DD 3854 3A7E 3BD7 and 12 more */
R6 screen_title(R3R2R1, R6)
{
  stab_seconds[2] = R3;
  stab_seconds[3] = R2;
  x3E3D = R1;
  gfx_clear();
  lcd_clear_text();
  gfx_show();
  gfx_pos(0, 0);
  gfx_bitmap(DPH1DPL1, stab_seconds[3], x3E3D);
  gfx_pos(0x0C, 0);
  t1 = gfx_bitmap(DPH1DPL1, c:cC1E6);
  t2 = battery_draw({R6,0x0C}, BYTE2(t1));
  gfx_show();
}

/* 085D8  wait for button code R7  called from 1AA4 1F6B 2009 20BA 314D 35CA 3617 3674 and 17 more */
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
    if (x3E3E == key) break;
  }
  latch1_bit4(1);
  return R4R5R6R7;
}

/* 08652  'U', answer 2Ah  called from 02FD 1EF4 5216 6063 7338 */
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

/* 08676  2Fh byte output header from a stored record  called from 7F1B 7F92 */
void header_from_store(R7)
{
  x1D0B = R7;
  checksum = checksum ^ R7;
  n4 = 7;
  while (1) {
    if (n4 >= 0x1B /*signed*/) break;
    rec_read_p[1]_w = rec_read_p[1]_w;
    t1 = (n4 < 0x1B /*signed*/);
    t2 = bank0_read(?(), ?());
    x[{rlc(n4, t1) - rlc(n4, t1) - CY((n4 & 0x80)),5} + (n4 + 0x1D00)] = t2;
    checksum = checksum ^ x[{rlc(n4, t1) - rlc(n4, t1) - CY((n4 & 0x80)),5} + (n4 + 0x1D00)];
    n4++;
  }
  ptr1_p = &stored_serial;
  t3 = checksum ^ stored_serial[1];
  checksum = checksum ^ stored_serial[1];
  x1D20 = stored_serial[1];
  checksum = stored_serial ^ t3;
  x1D21 = stored_serial;
  ptr1_p = &stored_version;
  checksum = stored_version[1] ^ (stored_serial ^ t3);
  x1D22 = stored_version[1];
  checksum = stored_version ^ (stored_version[1] ^ (stored_serial ^ t3));
  x1D23 = stored_version;
  x1D24 = 0;
  checksum = stored_version ^ (stored_version[1] ^ (stored_serial ^ t3));
  ptr2_p = &p_e0;
  n4 = 0x20;
  while (1) {
    if (n4 >= 0x2C /*signed*/) break;
    checksum = checksum ^ *[ptr2_p + {rlc(n4, n4 < 0x2C /*signed*/) - rlc(n4, n4 < 0x2C /*signed*/) - CY((n4 & 0x80)),n4} - 32];
    x[{rlc(n4, carry({rlc(n4, n4 < 0x2C /*signed*/) - rlc(n4, n4 < 0x2C /*signed*/) - CY((n4 & 0x80)),n4}, 0xFFE0)) - rlc(n4, carry({rlc(n4, n4 < 0x2C /*signed*/) - rlc(n4, n4 < 0x2C /*signed*/) - CY((n4 & 0x80)),n4}, 0xFFE0)) - CY((n4 & 0x80)),5} + (n4 + 0x1D00)] = *[ptr2_p + {rlc(n4, n4 < 0x2C /*signed*/) - rlc(n4, n4 < 0x2C /*signed*/) - CY((n4 & 0x80)),n4} - 32];
    n4++;
  }
  n4 = 0x2C;
  while (1) {
    if (n4 >= 0x2F /*signed*/) break;
    checksum = checksum;
    x[{rlc(n4, n4 < 0x2F /*signed*/) - rlc(n4, n4 < 0x2F /*signed*/) - CY((n4 & 0x80)),5} + (n4 + 0x1D00)] = 0;
    n4++;
  }
}

/* 087C6  2Fh byte output header from the settings  called from 374F 535D 6248 */
void header_build(R4R5, R7)
{
  x3E3F = R7;
  x3E40 = R4;
  x3E41 = R5;
  checksum = 0;
  memcpy(0x1D02, 5);
  ptr1_p = &x3E40;
  t1 = checksum ^ x3E40;
  checksum = checksum ^ x3E40;
  checksum = x3E41 ^ t1;
  x1D09 = x3E41;
  x1D0A = x3E40;
  checksum = x3E3F ^ (x3E41 ^ t1);
  x1D0B = x3E3F;
  i = 7;
  n4 = 5;
  while (1) {
    if ((n4 < 0 /*signed*/)) break;
    checksum = checksum ^ x[{rlc(n4, n4 < 0 /*signed*/) - rlc(n4, n4 < 0 /*signed*/) - CY((n4 & 0x80)),0x0C} + (n4 + 0x2100)];
    x[&out_buf + i] = x[{rlc(n4, n4 < 0 /*signed*/) - rlc(n4, n4 < 0 /*signed*/) - CY((n4 & 0x80)),0x0C} + (n4 + 0x2100)];
    i++;
    n4--;
  }
  checksum = checksum ^ battery >> 1;
  x1D12 = battery >> 1;
  if (x3E3F != 0x44) {
    if (x3E3F != 0x53) {
      if (x3E3F == 0x41) {
        word1_w = other_time_w;
      }
    } else {
      word1_w = p_survey_period;
    }
  } else {
    word1_w = p_dose_period;
  }
  ptr1_p = &word1;
  t2 = checksum ^ word1;
  checksum = checksum ^ word1;
  checksum = word1[1] ^ t2;
  x1D13 = word1[1];
  x1D14 = word1;
  checksum = p_range ^ (word1[1] ^ t2);
  x1D15 = p_range;
  checksum = gain ^ (p_range ^ (word1[1] ^ t2));
  x1D16 = gain;
  word1 = BYTE1(int(10f *. stab_peak_l));
  word1[1] = LO(int(10f *. stab_peak_l));
  ptr1_p = &word1;
  t3 = checksum ^ word1;
  checksum = checksum ^ word1;
  checksum = word1[1] ^ t3;
  x1D17 = word1[1];
  x1D18 = word1;
  word1 = BYTE1(int(10f *. stab_fwhm_l));
  word1[1] = LO(int(10f *. stab_fwhm_l));
  ptr1_p = &word1;
  t4 = checksum ^ word1;
  checksum = checksum ^ word1;
  checksum = word1[1] ^ t4;
  x1D19 = word1[1];
  x1D1A = word1;
  if (p_dose_unit != 1) {
    if (p_dose_unit == 2) goto L89D4;
    if (p_dose_unit != 0) goto L89DC;
    x3E3F = 0x52;
  } else {
    x3E3F = 0x47;
    goto L89E2;
L89D4:
    x3E3F = 0x53;
    goto L89E2;
L89DC:
    x3E3F = 0x49;
  }
L89E2:
  t5 = checksum ^ x3E3F;
  checksum = checksum ^ x3E3F;
  x1D1B = x3E3F;
  ptr1_p = &pulses_block;
  checksum = pulses_block[3] ^ t5;
  checksum = pulses_block[2] ^ (pulses_block[3] ^ t5);
  checksum = pulses_block[1] ^ (pulses_block[2] ^ (pulses_block[3] ^ t5));
  checksum = pulses_block ^ (pulses_block[1] ^ (pulses_block[2] ^ (pulses_block[3] ^ t5)));
  x1D1C = pulses_block[3];
  x1D1D = pulses_block[2];
  x1D1E = pulses_block[1];
  x1D1F = pulses_block;
  ptr1_p = &stored_serial;
  checksum = stored_serial ^ (pulses_block ^ (pulses_block[1] ^ (pulses_block[2] ^ (pulses_block[3] ^ t5))));
  checksum = stored_serial[1] ^ (stored_serial ^ (pulses_block ^ (pulses_block[1] ^ (pulses_block[2] ^ (pulses_block[3] ^ t5)))));
  x1D20 = stored_serial[1];
  x1D21 = stored_serial;
  ptr1_p = &stored_version;
  checksum = stored_version ^ (stored_serial[1] ^ (stored_serial ^ (pulses_block ^ (pulses_block[1] ^ (pulses_block[2] ^ (pulses_block[3] ^ t5))))));
  checksum = stored_version[1] ^ (stored_version ^ (stored_serial[1] ^ (stored_serial ^ (pulses_block ^ (pulses_block[1] ^ (pulses_block[2] ^ (pulses_block[3] ^ t5)))))));
  x1D22 = stored_version[1];
  x1D23 = stored_version;
  x1D24 = 0;
  checksum = stored_version[1] ^ (stored_version ^ (stored_serial[1] ^ (stored_serial ^ (pulses_block ^ (pulses_block[1] ^ (pulses_block[2] ^ (pulses_block[3] ^ t5)))))));
  ptr2_p = &p_e0;
  n4 = 0x20;
  while (1) {
    if (n4 >= 0x2C /*signed*/) break;
    checksum = checksum ^ *[ptr2_p + {rlc(n4, n4 < 0x2C /*signed*/) - rlc(n4, n4 < 0x2C /*signed*/) - CY((n4 & 0x80)),n4} - 32];
    x[{rlc(n4, carry({rlc(n4, n4 < 0x2C /*signed*/) - rlc(n4, n4 < 0x2C /*signed*/) - CY((n4 & 0x80)),n4}, 0xFFE0)) - rlc(n4, carry({rlc(n4, n4 < 0x2C /*signed*/) - rlc(n4, n4 < 0x2C /*signed*/) - CY((n4 & 0x80)),n4}, 0xFFE0)) - CY((n4 & 0x80)),5} + (n4 + 0x1D00)] = *[ptr2_p + {rlc(n4, n4 < 0x2C /*signed*/) - rlc(n4, n4 < 0x2C /*signed*/) - CY((n4 & 0x80)),n4} - 32];
    n4++;
  }
  n4 = 0x2C;
  while (1) {
    if (n4 >= 0x2F /*signed*/) break;
    checksum = checksum;
    x[{rlc(n4, n4 < 0x2F /*signed*/) - rlc(n4, n4 < 0x2F /*signed*/) - CY((n4 & 0x80)),5} + (n4 + 0x1D00)] = 0;
    n4++;
  }
}

/* 08B3A  first 15h bytes of a stored record  called from 38CC 52D9 61C4 */
void header_store(R7)
{
  x3E42 = R7;
  rec_addr_w = rec_addr_w;
  bank0_write(x3E42, ?(), ?());
  n4 = 5;
  while (1) {
    if ((n4 < 0 /*signed*/)) break;
    rec_addr_w = rec_addr_w;
    bank0_write(x[{rlc(n4, n4 < 0 /*signed*/) - rlc(n4, n4 < 0 /*signed*/) - CY((n4 & 0x80)),0x0C} + (n4 + 0x2100)], ?(), ?());
    n4--;
  }
  rec_addr_w = rec_addr_w;
  bank0_write(battery >> 1, ?(), ?());
  if (x3E42 != 0x44) {
    if (x3E42 != 0x53) {
      if (x3E42 == 0x41) {
        word1_w = other_time_w;
      }
    } else {
      word1_w = p_survey_period;
    }
  } else {
    word1_w = p_dose_period;
  }
  ptr1_p = &word1;
  rec_addr_w = rec_addr_w;
  bank0_write(*[ptr1_p + 1], ?(), ?());
  rec_addr_w = rec_addr_w;
  bank0_write(*[ptr1_p], ?(), ?());
  rec_addr_w = rec_addr_w;
  bank0_write(p_range, ?(), ?());
  rec_addr_w = rec_addr_w;
  bank0_write(gain, ?(), ?());
  word1 = BYTE1(int(10f *. stab_peak_l));
  word1[1] = LO(int(10f *. stab_peak_l));
  ptr1_p = &word1;
  rec_addr_w = rec_addr_w;
  bank0_write(*[ptr1_p + 1], ?(), ?());
  rec_addr_w = rec_addr_w;
  bank0_write(*[ptr1_p], ?(), ?());
  word1 = BYTE1(int(10f *. stab_fwhm_l));
  word1[1] = LO(int(10f *. stab_fwhm_l));
  ptr1_p = &word1;
  rec_addr_w = rec_addr_w;
  bank0_write(*[ptr1_p + 1], ?(), ?());
  rec_addr_w = rec_addr_w;
  bank0_write(*[ptr1_p], ?(), ?());
  if (p_dose_unit != 1) {
    if (p_dose_unit == 2) goto L8DB5;
    if (p_dose_unit != 0) goto L8DBD;
    x3E42 = 0x52;
  } else {
    x3E42 = 0x47;
    goto L8DC3;
L8DB5:
    x3E42 = 0x53;
    goto L8DC3;
L8DBD:
    x3E42 = 0x49;
  }
L8DC3:
  rec_addr_w = rec_addr_w;
  bank0_write(x3E42, ?(), ?());
  ptr2_p = &pulses_block;
  rec_addr_w = rec_addr_w;
  bank0_write(*[ptr2_p + 3], ?(), ?());
  rec_addr_w = rec_addr_w;
  bank0_write(*[ptr2_p + 2], ?(), ?());
  rec_addr_w = rec_addr_w;
  bank0_write(*[ptr2_p + 1], ?(), ?());
  rec_addr_w = rec_addr_w;
  bank0_write(*[ptr2_p], ?(), ?());
}

/* 08EAB */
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
      n1_w = 0;
      while (1) {
        if (n1_w >= 0xC350) {
          break;
        }
        A = n1[1] ^ 0xC8;
        if (n1[1] == 0xC8) {
          A = n1 ^ 0xAF;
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
        n1[1]++;
        if (n1[1] == 0) {
          n1++;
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

/* 08FD0  self test 'T', range relay state 'G', switch if needed (R7: 0 = 1.5 MeV, 1 = 3 MeV)  called from 1E4F 5127 5F58 72B8 */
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
    if (P3.4) break;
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

/* 0903B  day, hour, minute, second as seconds  called from 1B69 5FB8 7A43 */
R4R5R6R7 clock_seconds()
{
  rtc_control = 0x40;
  t1 = bcd_to_bin(rtc_sec);
  long1_l = t1;
  t2 = {long1,long1[1],long1[2],t1};
  t3 = bcd_to_bin(rtc_min);
  long1_l = t2 + t3 * 60;
  t4 = bcd_to_bin(rtc_hour);
  long1_l = t2 + t3 * 60 + t4 * 3600;
  t5 = bcd_to_bin(rtc_date);
  long1_l = t2 + t3 * 60 + t4 * 3600 + t5 * 86400;
  rtc_control = 0;
  return t2 + t3 * 60 + t4 * 3600 + t5 * 86400;
}

/* 090D6  put the old gain back after a failed stabilisation  called from 73A5 745A 761B 7A69 */
R5R6 stab_restore(C)
{
  p_ana_livetime = livetime_saved;
  gain = gain_saved;
  gain_f_l = gain_f_saved_l;
  t1 = dac_write(0x1CD6, gain_saved);
  p_ana_time_w = ana_time_saved_w;
  return {BYTE3(t1),BYTE2(t1),BYTE1(t1),ana_time_saved[1]};
}

/* 09109 */
void state_library(R6)
{
  lcd_clear_text();
  text_pos(0, 2);
  print(" LIBRARY IN USE ");
  text_pos(0, 4);
  print(&library);
  n1_w = 0x0011;
  j_w = 5;
  while (1) {
    if (x[&library + n1_w] == 0xFF) break;
    text_pos(j, i);
    print(x:(0xE00C + n1_w));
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
    t3 = carry(0x14, n1[1]);
    n1[1] += 0x14;
    n1 += CY(t3);
  }
  text_pos(0, 0x0E);
  print("LONG PRESS DOWN   TO CONTINUE   ");
  wait_key({R6,0xB2}, 0x0E);
  goto_state(&next_state);
}

/* 091BC */
void state_spec_scan(R6)
{
  lcd_clear_text();
  A = spec_count;
  if (spec_count == 0) {
    A = spec_count[1];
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
  n1_w = 0;
  while (1) {
    if (n1_w >= rec_count_w) {
      break;
    }
    t1 = bank0_read(x[{LO(n1 * 3) + HI(n1[1] * 3 + 0x2583),n1[1] * 3 + 0x83} + 1], x[{LO(n1 * 3) + HI(n1[1] * 3 + 0x2583),n1[1] * 3 + 0x83} + 2]);
    if (t1 == 0x41) {
      t2 = x[{LO(n1 * 3) + HI(n1[1] * 3 + 0x2583),n1[1] * 3 + 0x83} + 1]_w;
      x[&scan_list + {HI(i * 9),LO(i * 9)}] = x[{LO(n1 * 3) + HI(n1[1] * 3 + 0x2583),n1[1] * 3 + 0x83}];
      x[0x38D3 + {HI(i * 9),LO(i * 9)}]_w = t2;
      j = 1;
      while (1) {
        if ((6 < j)) break;
        t3 = bank0_read(HI(x[{LO(n1 * 3) + HI(n1[1] * 3 + 0x2583),n1[1] * 3 + 0x83} + 1]_w + j), x[{LO(n1 * 3) + HI(n1[1] * 3 + 0x2583),n1[1] * 3 + 0x83} + 2] + j);
        x[{HI(i * 9),LO(i * 9)} + 0x38D4 + j] = t3;
        j++;
      }
      i++;
    }
    n1[1]++;
    if (n1[1] == 0) {
      n1++;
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
          if (key == 0x33) goto L948C;
          if (key == 0xB2) goto L9495;
          if (key != 0x30) {
            R5 = BYTE2(t7);
            R6 = BYTE1(t7);
          } else {
            i--;
            R5 = BYTE2(t7);
            R6 = BYTE1(t7);
            if (i == 0xFF) {
              i = spec_count[1] - 1;
            }
            key = 0x51;
          }
        } else {
          i++;
          R5 = spec_count[1];
          R6 = BYTE1(t7);
          if (i == spec_count[1]) {
            if (0 == spec_count) {
              i = 0;
            }
          }
          key = 0x51;
          goto L9688;
L948C:
          goto_state(&next_state);
L9495:
          range_saved = p_range;
          ptr1_p = 0x040041;
          t8 = bank0_read(HI(x[0x38D3 + {HI(i * 9),LO(i * 9)}]_w + 8), x[0x38D4 + {HI(i * 9),LO(i * 9)}] + 8);
          *(ptr1_p + 1) = t8;
          t9 = bank0_read(HI(x[0x38D3 + {HI(i * 9),LO(i * 9)}]_w + 9), x[0x38D4 + {HI(i * 9),LO(i * 9)}] + 9);
          *(ptr1_p) = t9;
          ptr1_p = &p_range;
          t10 = bank0_read(HI(x[0x38D3 + {HI(i * 9),LO(i * 9)}]_w + 0x000A), x[0x38D4 + {HI(i * 9),LO(i * 9)}] + 0x0A);
          *(ptr1_p) = t10;
          n2_l = 0x00150000;
          while (1) {
            if (n3 >= 1) {
              break;
            }
            ptr1_w = HI(n3_w * 2 + 5) + 0x0200;
            ptr1[2] = n3[1] * 2 + 5;
            n2[1]++;
            R2R1 = x[0x38D3 + {HI(i * 9),LO(i * 9)}]_w;
            A = n2[1];
            R6 = n2;
            if (n2[1] == 0) {
              n2++;
            }
            t11 = bank0_read(HI({R2,A - 1} + R6R1), A - 1 + R1);
            *(ptr1_p + 1) = t11;
            n2[1]++;
            R2R1 = x[0x38D3 + {HI(i * 9),LO(i * 9)}]_w;
            A = n2[1];
            R6 = n2;
            if (n2[1] == 0) {
              n2++;
            }
            t12 = bank0_read(HI({R2,A - 1} + R6R1), A - 1 + R1);
            *(ptr1_p) = t12;
            n3[1]++;
            if (n3[1] == 0) {
              n3++;
            }
          }
          last_seconds_w = seconds_w;
          dead_sum_l = spectrum[2]_w;
          dead_sum_l = dead_sum_l * 65536;
          t13 = BYTE2(dead_sum[1]_p + spectrum_w);
          t14 = HI(dead_sum[2]_w + spectrum_w);
          dead_sum_l += spectrum_w;
          spectrum_l = 0;
          view_no[1] = i + 1;
          view_no = rlc(0, carry(i, 1));
          peak_count_w = 0;
          auto_scale = 1;
          stored_view = 1;
          next_state[1]_w = 0x0206;
          goto_address(c:state_see_spectrum);
          R5 = t13;
          R6 = t14;
        }
      }
L9688:
      if (key == 0x51) break;
    }
  }
}

/* 09695  mean of the last results  called from 788E 792F */
R4R5R6R7 fwhm_average(R4R5R6R7)
{
  A = fwhm_pos[1];
  R0 = 2;
  R6 = fwhm_pos;
  while (1) {
    t1 = R0 - 1 != 0;
    R0 = R0 - 1;
    R6 = HI(R6A * 2);
    A = A * 2;
    if (!t1) break;
  }
  x[&fwhm_ring + R6A]_l = pushed;
  t2 = fwhm_n[1] + 1;
  fwhm_n[1]++;
  if (t2 == 0) {
    fwhm_n++;
  }
  t3 = fwhm_pos[1] + 1;
  fwhm_pos[1]++;
  if (t3 == 0) {
    fwhm_pos++;
  }
  if ((4 < fwhm_pos_w)) {
    fwhm_pos_w = 0;
  }
  x3E46_l = 0;
  x3E44_w = 0;
  while (1) {
    if (x3E44_w >= fwhm_n_w) break;
    A = x3E45;
    R0 = 2;
    R6 = x3E44;
    while (1) {
      t4 = R0 - 1 != 0;
      R0 = R0 - 1;
      R6 = HI(R6A * 2);
      A = A * 2;
      if (!t4) break;
    }
    x3E46_l = pushed +. x[&fwhm_ring + R6A]_l;
    t5 = x3E45 + 1;
    x3E45++;
    if (t5 == 0) {
      x3E44++;
    }
  }
  x3E46_l = x3E46_l /. float(fwhm_n_w);
  if ((4 < fwhm_n_w)) {
    fwhm_n_w = 4;
  }
  return x3E46_l;
}

/* 0991C */
void isr_serial0(DPHDPL, A)
{
  RS0 = 1;
  RS1 = 0;
  if (!P1.4) {
    ser_p14 = 0;
  } else {
    ser_p14 = 1;
  }
  if (!P1.5) {
    ser_p15 = 0;
  } else {
    ser_p15 = 1;
  }
  P1.4 = 1;
  P1.5 = 1;
  if (!RI_0) {
    if (TI_0) goto L9950;
    while (1) {
      tx_pending = 0;
L994D:
      goto L9A3B;
L9950:
      TI_0 = 0;
      if (tx_busy) break;
    }
    if (tx_p == 5) {
      ser_byte = c[tx_p[1]_w];
      DPHDPL = tx_p[1]_w;
    } else {
      if (tx_p != 2) goto L994D;
      ser_byte = x[tx_p[1]_w];
      DPHDPL = tx_p[1]_w;
    }
    SBUF0 = ser_byte;
    tx_p[1]_w = DPHDPL + 1;
    if (tx_end == d0F) {
      if (tx_end[1] == d0E) {
        tx_busy = 0;
      }
    }
  } else {
    ser_byte = SBUF0;
    if (!rx_commands) {
      x[rx_put_w] = ser_byte;
      rx_count++;
      R6 = rx_put[1] + 1;
      R7 = HI(rx_put_w + 1);
      if (rx_end == d0F) {
        if (rx_end[1] == d0E) {
          R6R7 = 0x9D1F;
        }
      }
      rx_put = R7;
      rx_put[1] = R6;
    } else {
      if (ser_byte == 0x55) {
        SBUF0 = 0x2A;
      } else {
        A = ser_byte;
        if (ser_byte == 0x4D) {
          EA = 0;
          RS0 = 0;
          RS1 = 0;
          restore_settings();
          restart_menu();
        }
        if (A == 0x52) {
          remote = 0;
          rx_commands = 0;
          com_active = 0;
        } else {
          if (A != 0x10) {
            if (A - 0x10 == 1) goto L9A2B;
            if (A - 0x10 == 2) goto L9A2B;
            if (A - 0x10 == 3) goto L9A2B;
            if (ser_byte == 0x30) goto L9A2B;
            if (ser_byte - 0x30 == 1) goto L9A2B;
            if (ser_byte - 0x30 == 2) goto L9A2B;
            if (ser_byte - 0x30 == 3) goto L9A2B;
            if (ser_byte == 0xB2) goto L9A2B;
            if (ser_byte >= 0x41) goto L9A2B;
          } else {
L9A2B:
            if (4 >= key_count) {
              key_put(ser_byte);
              TR0 = 1;
            }
          }
        }
      }
    }
    RI_0 = 0;
  }
L9A3B:
  PSW = POP();
  if (!ser_p14) {
    P1.4 = 0;
  } else {
    P1.4 = 1;
  }
  if (!ser_p15) {
    P1.5 = 0;
  } else {
    P1.5 = 1;
  }
  return /*RETI*/;
}

/* 09A5A  timer 0, 50 ms (1 ms while a key is held) */
void isr_tick(R6R7, DPHDPL, R5, A, B)
{
  TR0 = 0;
  TH0 = 0x3C;
  TL0 = 0xB5;
  TR0 = 1;
  RS1 = 1;
  RS0 = 0;
  if (!P1.4) {
    tick_p14 = 0;
  } else {
    tick_p14 = 1;
  }
  if (!P1.5) {
    tick_p15 = 0;
  } else {
    tick_p15 = 1;
  }
  P1.4 = 1;
  P1.5 = 1;
  if (!key_scan) {
    if (dose_running) {
      SBUF1 = 0x59;
      t1 = slave_read(0x000A);
      slave_err = LO(t1);
      R6R7 = LO(t1);
      R5 = BYTE2(t1);
      if (!slave_first_done) goto L9AC4;
      t2 = dose_add();
      tick_counts_ready = 0;
      R6R7 = t2;
      if (beep_left == 0) {
        tick_counts_ready = 1;
      }
    } else {
      if (ana_running) {
        if (!slave_first_done) goto L9AC4;
      } else {
L9AC4:
        goto L9BCE;
      }
    }
    if (key_state != 0) {
      if (key_state == 1) goto L9B4C;
      if (key_state != 2) {
        if (key_state == 3) goto L9ADA;
        goto L9BA4;
      }
      goto L9B74;
L9ADA:
      goto L9B8D;
    }
    if (!P3.3) {
      key_t1--;
      if (key_t1 == 0) {
        key_code = (rl(P1, 2) & 3) + 0x10;
        if (((rl(P1, 2) & 3) + 0x10 < 0x12)) goto L9B0F;
        if (key_code != 0x12) goto L9B2F;
        key_state = 2;
        if ((4 < key_count)) goto L9B0C;
        t3 = key_code;
        key_put(key_code);
        key_t1 = 0x0A;
        R7 = t3;
      }
    }
    goto L9BCE;
L9B0C:
    goto L9BBC;
L9B0F:
    while (1) {
      key_state = 1;
      if (4 >= key_count) {
        key_put(key_code);
        t4 = key_code + 0x20;
        key_put(key_code + 0x20);
        key_t1 = 5;
        R7 = t4;
        goto L9BCE;
      }
      goto L9BBC;
L9B2F:
      key_state = 3;
      if (4 >= key_count) {
        key_put(key_code);
        t5 = key_code + 0x20;
        key_put(key_code + 0x20);
        R7 = t5;
      }
      key_t1 = 0x14;
      goto L9BCE;
L9B4C:
      if (P3.3) goto L9BAA;
      key_t1--;
      if (key_t1 != 0) goto L9BCE;
      A = key_accel;
      if (key_accel == 0x0F) {
        A = 0x0E;
      }
      key_accel = A + 1;
      key_step = c[&tab_key_step + A + 1];
    }
L9B74:
    if (!P3.3) {
      key_t1--;
      if (key_t1 != 0) goto L9B8A;
      key_put(0xB2);
      R7 = 0xB2;
    } else {
      key_put(0x32);
      R7 = 0x32;
      goto L9BAA;
L9B8A:
      while (1) {
        goto L9BCE;
L9B8D:
        if (P3.3) goto L9BAA;
        key_t1--;
        if (key_t1 == 0) break;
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
L9BA4:
      if (P3.3) {
L9BAA:
        key_state = 0;
        key_step = 1;
        key_code = 0;
        key_accel = 0;
        key_t1 = 1;
        goto L9BCE;
      }
    }
L9BBC:
    key_state = 4;
    key_step = 1;
    key_code = 0;
    key_accel = 0;
    key_t1 = 1;
L9BCE:
    tick20--;
    if (tick20 != 0) {
      if (batt_on) {
        if (tick20 == 0x0A) {
          batt_low = 0;
          battery_measure();
          if (p_nicd != 0) {
            R1 = 0x28;
          } else {
            R1 = 0x20;
          }
          if (battery != R1) {
            if (battery >= R1) goto L9C13;
            restore_settings();
            t8 = restart_menu();
            R7 = t8;
          }
          batt_low = 1;
          if (!batt_beeped) {
            batt_beeped = 1;
            beep(0x42);
            R7 = 0x42;
          }
        }
        if (tick20 == 0x0B) {
          if (!lcd_busy) {
            battery_draw(R6R7, R5);
          }
        }
      }
L9C13:
      goto L9CD6;
    }
    stab_left--;
    tick20_w = timer1s - 1 + 0x1400;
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
        key_code = 0;
        key_accel = 0;
        key_t1 = 1;
        key_state = 0;
        slave_started = 1;
        slave_first_done = 1;
        goto L9CD6;
      }
      second_flag = 1;
      t10 = HI(seconds_w + 1);
      seconds = HI(seconds_w + 1);
      t11 = seconds_lo + 1;
      seconds_lo++;
      if (p_ana_time == t10) {
        if (p_ana_time[1] == t11) {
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
        seconds_lo = 0;
        slave_first_done = 1;
        EX1 = 0;
        key_code = 0;
        key_accel = 0;
        key_t1 = 1;
        key_state = 0;
        SBUF1 = 0x59;
        t12 = slave_read(0x000A);
        slave_err = t12;
      } else {
        dose_tick();
        seconds_draw();
        survey_second = 1;
        t13 = seconds_lo + 1;
        seconds_lo++;
        if (t13 == p_survey_period) {
          seconds_lo = 0;
          survey_ready = 1;
        }
      }
    }
    if (clock_on) {
L9CD3:
      clock_draw();
    }
L9CD6:
    goto L9E2B;
  }
  TR0 = 0;
  TH0 = 0xFC;
  TL0 = 0x26;
  TR0 = 1;
  if (key_state == 0) goto L9CF9;
  if (key_state == 1) goto L9D63;
  if (key_state == 2) goto L9D63;
  if (key_state != 3) {
    goto L9DDD;
  }
  goto L9DB8;
L9CF6:
  while (1) {
    goto L9E2B;
L9CF9:
    key_all_up = 0;
    key_t3 = 4;
    if (!P3.3) goto L9D0A;
    while (1) {
      key_t1_w = key_t2 - 1 + 0x1E00;
      if (key_t2 != 0) goto L9CF6;
      goto L9E22;
L9D0A:
      key_code_prev = key_code;
      key_code = P1 & 0xC0;
      if ((P1 & 0xC0) == key_code_prev) break;
    }
    key_t2 = 0x64;
    key_t1--;
    if (key_t1 == 0) break;
  }
  if (4 == key_count) {
    key_t2 = 0x64;
    key_state = 4;
  } else {
    key_state = rl(key_code, 2) & 3;
    key_state++;
    t14 = (rl(key_code, 2) & 3) + 0x10;
    key_put((rl(key_code, 2) & 3) + 0x10);
    key_step = 1;
    key_accel = 0;
    if (t14 != 0x12) {
      key_put((rl(key_code, 2) & 3) + 0x30);
    }
    key_all_up = 0;
    key_t1_p = 0xFFC804;
    goto L9E2B;
    while (1) {
      goto L9E2B;
L9D63:
      if (!P3.3) {
        if (key_hold_wait) goto L9DAC;
        key_t1--;
        if (key_t1 != 0) continue;
        key_t1 = 0xFF;
        if (key_count == 4) {
          key_t1 = 1;
          goto L9E2B;
        }
        t15 = (rl(key_code, 2) & 3) + 0x10;
        key_put((rl(key_code, 2) & 3) + 0x10);
        key_put(t15 + 0x20);
        A = key_accel;
        if (key_accel == 0x0F) {
          A = 0x0E;
        }
        key_accel = A + 1;
        key_step = c[&tab_key_step + A + 1];
        goto L9E2B;
      }
      key_t2 = 0x64;
      key_state = 4;
      key_accel = 0;
      goto L9E2B;
L9DAC:
      key_t2--;
      if (key_t2 == 0) break;
    }
    key_t2 = 0xC8;
    goto L9E2B;
    while (1) {
      goto L9E2B;
L9DB8:
      if (P3.3) goto L9DCC;
      key_t1--;
      if (key_t1 != 0) continue;
      key_t1_w = key_t2 - 1 + 0x0100;
      if (key_t2 == 0) break;
    }
    key_put(0xB2);
    goto L9DD1;
L9DCC:
    key_put(0x32);
L9DD1:
    key_t2 = 0x64;
    key_state = 4;
    goto L9E2B;
    while (1) {
      goto L9E2B;
L9DDD:
      if (!P3.3) goto L9DF3;
      if (!key_all_up) {
        key_all_up = 1;
        key_t2_w = 0x6404;
      }
      key_t2--;
      if (key_t2 == 0) break;
    }
    key_all_up = 0;
    goto L9E22;
L9DF3:
    if ((rl(P1, 2) & 3) == 3) {
      key_t1--;
      if (key_t1 == 0) {
        key_t1 = 0xFF;
        key_t3--;
        if (key_t3 == 0) {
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
      key_t2_w = 0x6404;
    }
    goto L9E2B;
L9E22:
    key_scan = 0;
    IE1 = 0;
    EX1 = 1;
  }
L9E2B:
  if (key_scan) {
    ms50--;
    if (ms50 != 0) goto L9E43;
    ms50 = 0x32;
  }
  if (dose_running) {
    if (alarm_ticks != 0) {
      alarm_ticks--;
    }
  }
  if (timer55 != 0) {
    timer55--;
  }
L9E43:
  if (!tick_p14) {
    P1.4 = 0;
  } else {
    P1.4 = 1;
  }
  if (!tick_p15) {
    P1.5 = 0;
  } else {
    P1.5 = 1;
  }
  PSW = POP();
  return /*RETI*/;
}

/* 09E68  INT1: button pressed */
void isr_key()
{
  ET0 = 0;
  EX1 = 0;
  key_state = 0;
  key_code_w = 0xFFFF;
  key_t1_w = 0x1E64;
  ms50 = 0x32;
  TR0 = 0;
  TH0 = 0xFC;
  TL0 = 0x26;
  key_scan = 1;
  key_hold_wait = 0;
  TF0 = 0;
  ET0 = 1;
  TR0 = 1;
  return /*RETI*/;
}

/* 09E91 */
void isr_watchdog_beep(A, C)
{
  if (!remote) {
    if (!com_active) {
      EA = 0;
      TA = 0xAA;
      TA = 0x55;
      WDIF = 0;
      EA = 1;
      t1 = (beep_pattern >> 0 & 1);
      beep_pattern = rrc(beep_pattern, C);
      if (!t1) {
        TR2 = 0;
      } else {
        TR2 = 1;
      }
      beep_left--;
      if (beep_left != 0) goto L9EC1;
      TR2 = 0;
      T2MOD = 0;
      P1.0 = 1;
    }
  }
  EWDI = 0;
L9EC1:
  PSW = POP();
  return /*RETI*/;
}

/* 09EC6  called from 00D5 */
void hw_init()
{
  P2 = 0;
  P1.6 = 1;
  P1.7 = 1;
  P3.3 = 1;
  key_in_p = 0x2D2D00;
  key_scan = 0;
  key_hold_wait = 0;
  R2R1 = 0xFA00;
  R0 = 0;
  while (1) {
    t1 = R0 - 1 != 0;
    R0 = R0 - 1;
    if (t1) continue;
    while (1) {
      t2 = R1 - 1 != 0;
      R1 = R1 - 1;
      if (!t2) break;
    }
    t3 = R2 - 1 != 0;
    R2 = R2 - 1;
    if (!t3) break;
  }
  sel_latch1();
  x[R0] = 0x10;
  latch1_copy = 0x10;
  sel_ram();
  sel_latch0();
  x[R0] = 0xD5;
  latch0_copy = 0xD5;
  sel_ram();
  sp_saved = SP - 2;
  IT1 = 1;
  EX1 = 0;
  tick20 = 0x14;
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
  sp_saved = t4;
  sel_ram();
  R0 = 0x1E;
  while (1) {
    R1 = 0x64;
    while (1) {
      t5 = R1 - 1 != 0;
      R1 = R1 - 1;
      if (!t5) break;
    }
    t6 = R0 - 1 != 0;
    R0 = R0 - 1;
    if (!t6) break;
  }
  EA = 1;
  lcd_init();
}

/* 09F3D  jump to a state record {letter, address, menu, ...}, never returns  called from 03D5 0768 078A 0E21 19E7 1ABA 1CFC 1E3B and 35 more */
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
          i = x[&menu_pos + menu_no];
        }
      }
      msg_buf_w = R0 + 0x2A00;
      msg_buf[2] = menu_no;
      msg_buf[3] = i;
      com_send(4, &msg_buf);
      com_wait_tx();
    }
    goto *({POP(),POP()} + 0);
  }
  if (x[R2R1] == 0x54) {
    menu_no = x[R2R1 + 2];
    DPHDPL = cC61A_w + 1;
    if (remote) {
      msg_buf_w = c[cC61A_w] + 0x2A00;
      msg_buf[2] = menu_no;
      msg_buf[3] = x[&menu_pos + menu_no];
      com_send(4, &msg_buf);
      com_wait_tx();
    }
    goto *(c[DPHDPL]_w + 0);
  }
  goto *(x[R2R1 + 1]_w + 0);
}

/* 0A04C  called from 1D06 3128 9685 */
void goto_address(R2, R1)
{
  goto *(R2R1 + 0);
}

/* 0A057  pointer from a table of tables, plus R5  called from 0EDC 1254 12C2 14D6 154B 159D 3D25 3E5C and 3 more */
R1R2R3 table_ptr(R5, R2, R1)
{
  return c[R2R1]_p + R5;
}

/* 0A06D  byte (type 3: word) from a table of tables, plus R5  called from 0B83 0BB0 0F3A 0F69 1093 10D2 1277 12E7 and 2 more */
R6R7 table_value(R5, R2, R1)
{
  DPHDPL = c[R2R1 + 1]_w + R5;
  if (3 == c[R2R1]) {
    R6 = c[DPHDPL];
    DPHDPL = DPHDPL + 1;
  }
  return {R4,R5,R6,c[DPHDPL]};
}

/* 0A092  called from 036B 07F9 0924 7B4A A666 A685 */
void wait_timer55(A)
{
  while (1) {
    if (timer55 == 0) break;
  }
}

/* 0A0CB  called from 9A34 9B03 9B1B 9B23 9B3B 9B43 9B7C 9B84 and 6 more */
void key_put(R7)
{
  if (0x33 == key_in) {
    key_in = 0x2D;
  }
  key_in++;
  key_count++;
  d[key_in] = R7;
}

/* 0A0DC  called from 0471 05B7 0C9A 19B0 1D86 247D 3DB3 5EB5 and 10 more */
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

/* 0A0F3  called from 0200 1669 19A3 1A9F 1CF3 1EF1 1FB2 209D and 20 more */
void key_flush()
{
  while (1) {
    if (key_scan) continue;
    if (P3.3) break;
  }
  key_in_p = 0x2D2D00;
  key_code = 0;
}

/* 0A106  called from 529E 5377 558A 5CA8 7085 */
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

/* 0A11C  called from 5CD8 5EED 5F1A 70AA 70DA */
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

/* 0A12A  R7: 'W' and 'T' wait until it ends  called from 0365 0384 0467 0620 0648 1BD5 1F66 2004 and 20 more */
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
      beep_pattern = 0xFF;
      if (R7 != 0x57) goto LA176;
      while (1) {
        if (beep_left != 0) continue;
        goto LA184;
LA176:
        if (R7 != 0x54) break;
        beep_pattern = 0x2A;
      }
      if (R7 == 0x42) {
        beep_pattern = 0x2A;
      }
    }
  }
LA184:
}

/* 0A185  called from 3743 5355 6240 7638 77EC 7AD8 7E33 */
void com_on()
{
  com_active = 1;
  rx_get_w = 0x1F9D;
  rx_put_w = 0x1F9D;
  rx_count = 0;
  rx_end_w = 0x20C8;
  T2CON = 0x34;
  RCAP2L = 0xD9FF;
  SCON0 = 0x70;
  ES0 = 1;
}

/* 0A1BE  called from 15FA 384A 5EE7 6339 7112 766A 77FF 7AD5 and 2 more */
void com_off()
{
  if (!remote) {
    while (1) {
      if (!tx_pending) break;
    }
    com_active = 0;
    ES0 = 0;
  }
}

/* 0A1C9  called from 07C4 09C7 168C 3847 536D 5A66 5EE4 6258 and 11 more */
void com_wait_tx()
{
  while (1) {
    if (!tx_pending) break;
  }
}

/* 0A1CD  called from 081E 087D 08EA 7AE8 */
R7 com_get()
{
  rx_count--;
  R5 = HI(rx_get_w + 1);
  R6 = rx_get[1] + 1;
  R7 = x[rx_get_w];
  if (rx_end == HI(rx_get_w + 1)) {
    if (rx_end[1] == R6) {
      R5 = 0x1F;
      R6 = 0x9D;
    }
  }
  rx_get = R5;
  rx_get[1] = R6;
  return R7;
}

/* 0A206  called from 07C1 09C4 1689 3844 536A 5A63 5EE1 6255 and 11 more */
R6 com_send(R4R5, R3R2R1)
{
  tx_p = R3;
  tx_p[1] = R2;
  tx_p[2] = R1;
  tx_end_w = R2R1 + R4R5;
  tx_busy = 1;
  tx_pending = 1;
  ES0 = 1;
  TI_0 = 1;
}

/* 0A22A  called from 02FA */
void slave_link_init()
{
  SMOD_1 = 1;
  SCON1 = 0x90;
}

/* 0A230  R7:R6 = byte count (low, high) into 2208; R7 0 good, 1 timeout, 2 bad checksum  called from 030D 0320 1F0F 5224 6071 7346 865D 8FBC and 6 more */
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
      if (RI_1) goto LA251;
      t1 = R2 - 1 != 0;
      R2 = R2 - 1;
      if (t1) continue;
      t2 = R3 - 1 != 0;
      R3 = R3 - 1;
      if (!t2) break;
    }
    EA = 1;
    return {R4,R5,R6,1};
LA251:
    RI_1 = 0;
    x[DPHDPL] = SBUF1;
    t3 = R7 != DPL1 + 1;
    DPHDPL = DPHDPL + 1;
    DPH1 = HI(DPH1DPL1 + 1);
    DPL1 = DPL1 + 1;
    R4 = R4 ^ R5;
    R5 = SBUF1;
    if (t3) continue;
    if (R6 == DPH1) break;
  }
  if (R5 != R4) {
    R7 = 2;
  } else {
    R7 = 0;
  }
  EA = 1;
  return R4R5R6R7;
}

/* 0A27A  called from 0306 0319 1F01 1F08 1F2B 1FAF 228E 22FA and 18 more */
void slave_cmd(R7)
{
  SBUF1 = R7;
}

/* 0A27D  called from 390B 393C 396D 399B 39EB 3A1F 595E 598C and 22 more */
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

/* 0A2A0  called from 7EFE 7F41 7FF1 869D 923F 92AD 94C8 94FA and 3 more */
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

/* 0A2C3  called from 1690 */
void nvram_clear()
{
  sel_ram();
  DPHDPL = 0xFFF7;
  A = 0;
  R0 = x0000;
  R1 = x0001;
  R2 = sp_saved;
  while (1) {
    x[DPHDPL] = A;
    DPL = DPL - 1;
    if (DPL != 0) continue;
    DPH = DPH - 1;
    if (DPH == 0) break;
  }
  x0000 = R0;
  x0001 = R1;
  sp_saved = R2;
}

/* 0A2E8  called from 02F7 1E52 512A 5F5B 72BB 8EC1 8FE8 */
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
    if (!t2) break;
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
    if (!t4) break;
  }
}

/* 0A310  called from 01FD 044F 8EC6 8F7D 8FB0 */
void power_bit(R7, R0)
{
  if (R7 != 0) {
    if (R7 != 1) {
      R2R1 = 0x0F00;
      R0 = 0;
      while (1) {
        if (P3.3) goto LA333;
        t1 = R0 - 1 != 0;
        R0 = R0 - 1;
        if (t1) continue;
        t2 = R1 - 1 != 0;
        R1 = R1 - 1;
        if (t2) continue;
        t3 = R2 - 1 != 0;
        R2 = R2 - 1;
        if (!t3) break;
      }
    }
    sel_latch1();
    x[R0] = latch1_copy | 0x40;
    latch1_copy = latch1_copy | 0x40;
    sel_ram();
    return;
  }
LA333:
  sel_latch1();
  x[R0] = latch1_copy & 0xBF;
  latch1_copy = latch1_copy & 0xBF;
  sel_ram();
}

/* 0A341  called from 01F1 1AD9 8EFC 9BDE */
void battery_measure()
{
  battery = 0;
  R0 = 0;
  if (P3.5) {
    while (1) {
      if (!P3.5) goto LA34F;
      t1 = R0 - 1 != 0;
      R0 = R0 - 1;
      if (!t1) break;
    }
    return;
LA34F:
    while (1) {
      battery++;
      if (P3.5) break;
    }
    while (1) {
      battery++;
      if (!P3.5) break;
    }
    while (1) {
      battery++;
      if (P3.5) break;
    }
    while (1) {
      battery++;
      if (!P3.5) break;
    }
  } else {
    while (1) {
      if (P3.5) goto LA36C;
      t2 = R0 - 1 != 0;
      R0 = R0 - 1;
      if (!t2) break;
    }
    return;
LA36C:
    while (1) {
      battery++;
      if (!P3.5) break;
    }
    while (1) {
      battery++;
      if (P3.5) break;
    }
    while (1) {
      battery++;
      if (!P3.5) break;
    }
    while (1) {
      battery++;
      if (P3.5) break;
    }
  }
  if (battery >= 0x41) {
    if ((0x86 < battery)) {
      battery = 0x86;
    }
  } else {
    battery = 0x41;
  }
  battery = c[&tab_battery + battery];
}

/* 0A3E6  called from 0432 0AE6 1ADC 85D1 9C10 */
R5R6 battery_draw(R6R7, R5)
{
  P1.5 = 0;
  P1.4 = 1;
  x0001 = 0x47;
  P1.5 = 1;
  R1 = battery;
  R3 = x0001;
  R4 = x0001;
  if (batt_low) {
    if (!batt_blink) {
      batt_blink = 1;
      R1 = 0;
      goto LA421;
    }
    batt_blink = 0;
  }
  if (p_nicd != 0) {
    DPHDPL = 0xA525;
  } else {
    DPHDPL = 0xA4C8;
  }
  battery_bitmap(DPHDPL, LO((R1 - 0x1F) * 3));
LA421:
  P1.5 = 0;
  P1.4 = 1;
  x0001 = 0x4C;
  DPHDPL = 0x100D;
  DPH1 = 0x14;
  DPL1 = 0xDC;
  R2 = 9;
  while (1) {
    if (batt_low) {
      if (batt_blink) {
        battery_bitmap(0xC214, R1);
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
    if (!t1) break;
  }
  P1.5 = 0;
  x0001 = 0x46;
  x0000 = R4;
  x0000 = R3;
  x0001 = 0x42;
  P1.5 = 1;
  return R4R5R6R7;
}

/* 0A4BB  called from A41E A45D */
R1R5R6R7 battery_bitmap(DPHDPL, R1)
{

}

/* 0A582  called from 99ED 9BA1 9BF9 9E13 */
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
  SP = sp_saved;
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

/* 0A5C6  called from 1AC0 1AEA 864E */
R7 latch1_bit4(R7, R0)
{
  t1 = latch1_copy & 0xEF | swap(R7);
  sel_latch1();
  x[R0] = t1;
  latch1_copy = t1;
  sel_ram();
  return swap(R7);
}

/* 0A5D8  called from 99EA 9B9B 9BF6 9E0D */
void restore_settings()
{
  P1.4 = 1;
  P1.5 = 1;
  d21_l = 0;
  d25_p = 0x000000;
  p_ana_livetime = livetime_saved;
  gain = gain_saved;
  p_ana_time_w = ana_time_saved_w;
  gain_f_l = gain_f_saved_l;
}

/* 0A62E  called from 1F8A 528A 601A */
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
      if (!t1) break;
    }
    t2 = R2 - 1 != 0;
    DPHDPL = DPHDPL + 1;
    R2 = R2 - 1;
    if (!t2) break;
  }
  rtc_control = 0;
}

/* 0A657  called from 902C */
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

/* 0A676  called from 9035 */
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

/* 0A695  called from 02D8 1A26 1E43 4AED 627A 72F2 90F6 */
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
    if (!t1) break;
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
    if (!t6) break;
  }
  t7 = latch0_copy | 0x11;
  latch0_copy = latch0_copy | 0x11;
  x[DPHDPL] = t7;
  sel_ram();
  return R4R5R6R7;
}

/* 0A6F0  called from 9CB2 */
void dose_tick()
{
  t1 = counts_second;
  counts_second = 0;
  t2 = counts_second[1];
  counts_second[1] = 0;
  t3 = counts_second[2];
  counts_second[2] = 0;
  t4 = counts_second[3];
  counts_second[3] = 0;
  counts_last = t1;
  counts_last[1] = t2;
  counts_last[2] = t3;
  counts_last[3] = t4;
  t5 = carry(counts_period[3], t4);
  counts_period[3] += t4;
  t6 = carry(counts_period[2], t3);
  counts_period[2] += t3 + CY(t5);
  t7 = carry(counts_period[1], t2);
  counts_period[1] += t2 + CY(t6);
  counts_period += CY(t7);
}

/* 0A730  called from 9AAD */
R6R7 dose_add()
{
  tick_counts_w = tick_word_w;
  t1 = carry(counts_second[3], tick_word[1]);
  counts_second[3] += tick_word[1];
  t2 = carry(counts_second[2], tick_word);
  counts_second[2] += tick_word + CY(t1);
  t3 = carry(counts_second[1], 0);
  counts_second[1] += CY(t2);
  counts_second += CY(t3);
  t4 = carry(live_ms_sum[3], dead_time[1]);
  live_ms_sum[3] += dead_time[1];
  t5 = carry(live_ms_sum[2], dead_time);
  live_ms_sum[2] += dead_time + CY(t4);
  t6 = carry(live_ms_sum[1], 0);
  live_ms_sum[1] += CY(t5);
  live_ms_sum += CY(t6);
  return {R4,R5,dead_time,dead_time[1]};
}

/* 0A77F  called from 9EF3 9F22 A2E8 A6AE A795 A7B0 A7D3 A7E5 */
void sel_latch0()
{
  P1.4 = 0;
  P1.5 = 0;
}

/* 0A784  called from 0203 9EF0 9EFB 9F2C A2C3 A301 A32F A33D and 16 more */
void sel_ram()
{
  P1.4 = 1;
  P1.5 = 1;
}

/* 0A789  called from A812 A865 A88A A8B5 A8E7 AA35 AA5F AA6C */
void sel_lcd()
{
  P1.4 = 1;
  P1.5 = 0;
}

/* 0A78E  called from 9EE8 A325 A333 A5CE A657 A669 A676 A688 */
void sel_latch1()
{
  P1.4 = 0;
  P1.5 = 1;
}

/* 0A793  called from A80C */
void contrast_down(R0, A)
{
  sel_latch0();
  x[R0] = latch0_copy & 0x9F | 0x20;
  x[R0] = latch0_copy & 0x9F | 0x20 | 0x60;
  t1 = latch0_copy & 0x9F | 0x20 | 0x60;
  sel_ram();
  latch0_copy = t1;
}

/* 0A7AA  called from A802 */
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
    if (!t1) break;
  }
  sel_ram();
  PSW = POP();
}

/* 0A7CD  called from 02D0 0618 0640 1A1E */
R5 contrast_set(R7, R5, R0)
{
  if (backlight_s != 0) {
    sel_latch0();
    t1 = (latch0_copy | 0x40) & 0xDF;
    latch0_copy = (latch0_copy | 0x40) & 0xDF;
    x[R0] = t1;
    sel_ram();
    if (R7 != 0x20) goto LA7FB;
    sel_latch0();
    t2 = latch0_copy | 0x60;
    latch0_copy = latch0_copy | 0x60;
    x[R0] = t2;
    sel_ram();
  } else {
    beep(0x54);
  }
  return;
LA7FB:
  A = 0x20 - R7;
  R1 = 0x20 - R7;
  if (0x20 >= R7) {
    while (1) {
      t3 = contrast_up(R5, A);
      t4 = R1 - 1 != 0;
      R1 = R1 - 1;
      R5 = BYTE2(t3);
      if (!t4) break;
    }
    return;
  }
  A = ~(R1) + 1;
  R1 = ~(R1) + 1;
  while (1) {
    contrast_down(A);
    t5 = R1 - 1 != 0;
    R1 = R1 - 1;
    if (!t5) break;
  }
}

/* 0A812  called from 9F39 */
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

/* 0A887  called from 011D 0372 03DC 040B 0A8B 15E1 1959 1A7C and 22 more */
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
    if (!t1) break;
  }
  text_home();
}

/* 0A8A2  called from 0120 0375 03D9 0408 0A88 15E4 1BE5 85A4 and 2 more */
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
    if (!t2) break;
  }
}

/* 0A8B5  called from A887 A89E */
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

/* 0A8E7  (column R7, line R5)  called from 014A 015A 01AF 01BF 02A0 037F 0394 0456 and 184 more */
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

/* 0A903  called from 0127 0137 0411 0426 0558 0588 05B4 0A1E and 43 more */
void gfx_pos(R7, R5)
{

}

/* 0A91E  called from 2990 29A6 29AD 29C2 29C9 2A13 2A20 2A32 and 13 more */
void pixel_set(DPHDPL, R7, R5)
{
  x[rr(R7 & 0xF8, 3) + ({HI(R5 * 0x0010),LO(R5 * 0x0010)} + 0x14CC)] = c[0xA95A + (R7 & 7)] | x[rr(R7 & 0xF8, 3) + ({HI(R5 * 0x0010),LO(R5 * 0x0010)} + 0x14CC)];
}

/* 0A962  called from 2963 */
void pixel_clear(DPHDPL, R7, R5)
{
  x[rr(R7 & 0xF8, 3) + ({HI(R5 * 0x0010),LO(R5 * 0x0010)} + 0x14CC)] = c[0xA99E + (R7 & 7)] & x[rr(R7 & 0xF8, 3) + ({HI(R5 * 0x0010),LO(R5 * 0x0010)} + 0x14CC)];
}

/* 0A9A6  called from 055D 057D 05F1 0A23 0A43 1386 13AB 13FA and 14 more */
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
    if (!t1) break;
  }
}

/* 0A9D9  called from 041F 0AD3 */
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
    if (!t2) break;
  }
}

/* 0A9F9  called from 0130 0140 042F 0AE3 15F4 1621 2ACC 523B and 23 more */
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
    if (!t2) break;
  }
}

/* 0AA31  called from 0153 01A8 01B8 01EE 02A9 038D 039D 045F and 198 more */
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

/* 0AA6C  called from AB46 */
void print_dec3(R7)
{
  sel_lcd();
  EA = 0;
  x0001 = 0x42;
  EA = 1;
  if (R7 / 0x64 == 0) {
    print_digit_seen = 0;
    A = 0x20;
    B = R7 % 0x64;
    R0 = 0;
  } else {
    print_digit_seen = 1;
    A = R7 / 0x64 + 0x30;
    B = R7 % 0x64;
    R0 = 0;
  }
  x[R0] = A;
  A = B / 0x0A;
  B = B % 0x0A;
  if (!print_digit_seen) {
    if (A != 0) goto LAA9D;
    A = 0x20;
  } else {
LAA9D:
    A = A + 0x30;
  }
  x[R0] = A;
  x[R0] = B + 0x30;
  sel_ram();
}

/* 0AAA9  called from 9CD3 */
void clock_draw()
{
  rtc_control = 0x40;
  if (!clock_colon) {
    clock_colon = 1;
    R1 = swap(rtc_hour & 0xF0) + 0x30;
    R2 = (rtc_hour & 0x0F) + 0x30;
    R3 = 0x3A;
    R4 = swap(rtc_min & 0xF0) + 0x30;
    R5 = (rtc_min & 0x0F) + 0x30;
  } else {
    clock_colon = 0;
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

/* 0AB26  called from 9CB5 */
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
  print_dec3(seconds_lo + 1);
  P1.5 = 0;
  P1.4 = 1;
  x0001 = 0x46;
  x0000 = t2;
  x0000 = t2;
  x0001 = 0x42;
  P1.5 = 1;
}

/* 0C3AB  copy the graphics buffer 14CC to the display  called from 0143 0378 03DF 0462 058B 05F8 0A4A 0A8E and 32 more */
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
    if (!t2) break;
  }
  P1.5 = 1;
}

/* 0C3DB  called from 24A1 24AE 25B3 */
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
      if (!t1) break;
    }
    t2 = R2 - 1 != 0;
    R2 = R2 - 1;
    if (!t2) break;
  }
  P1.5 = 1;
}

/* 0C40A  called from 1EEE 2070 2201 24AB 257D */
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
    if (!t1) break;
  }
}

/* 0C43A  called from 56C6 */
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
    if (!t2) break;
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
      if (!t3) break;
    }
    x[DPHDPL] = 1;
    t4 = R1 - 1 != 0;
    R2R1 = R1 - 1 + 0x0E00;
    DPHDPL = DPHDPL + 1;
    if (!t4) break;
  }
  DPHDPL = 0x1F3A;
  A = grid_shift + 1;
  if (grid_shift + 1 == 9) {
    A = 1;
  }
  x[DPHDPL] = A;
  DPHDPL = 0x18AC;
  R0 = A;
  while (1) {
    t5 = R0 - 1 != 0;
    DPHDPL = DPL + {DPH,0x10};
    R0 = R0 - 1;
    if (!t5) break;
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
    if (!t7) break;
  }
  DPHDPL = 0x18CC;
  A = 0xFF;
  R2 = 0x10;
  while (1) {
    x[DPHDPL] = A;
    t8 = R2 - 1 != 0;
    DPHDPL = DPHDPL + 1;
    R2 = R2 - 1;
    if (!t8) break;
  }
  DPHDPL = 0x1CBC;
  A = 0xFF;
  R2 = 0x10;
  while (1) {
    x[DPHDPL] = A;
    t9 = R2 - 1 != 0;
    DPHDPL = DPHDPL + 1;
    R2 = R2 - 1;
    if (!t9) break;
  }
  x18B0 = 0x80;
  x18B4 = 0x80;
  x18B8 = 0x80;
  x18C0 = 0x80;
  x18C4 = 0x80;
  x18C8 = 0x80;
}

/* 0C4DE  called from 292A 29F9 2B87 2D10 2D32 */
R7 counts_to_y(R6R7)
{
  R5 = y_scale;
  if (y_scale != 0) {
    while (1) {
      t1 = R5 - 1 != 0;
      R5 = R5 - 1;
      R7 = LO(R6R7 >> 1);
      R6 = R6 >> 1;
      if (!t1) break;
    }
  }
  if (0x5A >= R7) {
    if (R6 == 0) {
      t2 = 0x5A - R7 >= 0x1C;
      R7 = 0x5A - R7;
      if (t2) goto LC4FE;
    }
  }
  R7 = 0x1C;
LC4FE:
  return R7;
}

/* 0C4FF  256 channels to 128 columns and the vertical scale  called from 2209 2585 27CE */
void spectrum_fold(R7)
{
  R2R1 = 0;
  R0 = 0x80;
  if (R7 != 0) {
    if (R7 == 1) goto LC552;
    if (R7 == 2) goto LC558;
    if (R7 == 3) goto LC55E;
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
    if (!t2) break;
  }
  goto LC589;
LC552:
  DPHDPL = 5;
  goto LC564;
LC558:
  DPHDPL = 0x0085;
  goto LC564;
LC55E:
  DPHDPL = 0x0105;
LC564:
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
    if (!t5) break;
  }
LC589:
  if (auto_scale) {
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

/* 0C5A9  called from 1BEB */
void end_time()
{
  next_sec = t_sec;
  R4 = LO(t_hour / 0x10 * 0x000A) + t_hour % 0x10;
  R5 = LO(t_min / 0x10 * 0x000A) + t_min % 0x10;
  R6 = p_repeat_min + 1;
  R7 = p_repeat_min[1];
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
    if (!t4) break;
  }
  next_min = swap(R5 / 0x0A) + R5 % 0x0A;
  next_hour = swap(R4 / 0x0A) + R4 % 0x0A;
}

/* 0C60B  called from 9046 9060 9088 90B0 */
R7 bcd_to_bin(R7)
{
  return LO(R7 / 0x10 * 0x000A) + R7 % 0x10;
}

/* 10000  only reached when a reset happens with bank 1 selected */
void reset_b1(R0)
{
  P1.4 = 0;
  P1.5 = 0;
  x[R0] = 0xD5;
  P1.4 = 1;
  P1.5 = 1;
  idle_b1();
}

/* 10004 */
void idle_b1()
{
  while (1) {
    return;
    A = 0;
    R0 = 0x7F;
    while (1) {
      d[R0] = A;
      t1 = R0 - 1 != 0;
      R0 = R0 - 1;
      if (!t1) break;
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
    x[&raw_buf + {HI(i * 4),LO(i * 4)}]_l = float(x[i * 2 + 5]_w);
    i++;
  }
  filt_dst_p = &smooth_buf;
  smooth(&raw_buf);
  filt_dst_l = 0x020A0505;
  filt_coef[1]_w = 0x17B1;
  derivative(&smooth_buf);
  filt_dst_l = 0x020E0505;
  filt_coef[1]_w = 0x183D;
  derivative(&smooth_buf);
  f3_l = 0;
  i = 0x14;
  while (1) {
    if (i >= 0xFA) break;
    if (x[&smooth_buf + {HI(i * 4),LO(i * 4)}]_l != f3_l) {
      if (x[&smooth_buf + {HI(i * 4),LO(i * 4)}]_l >= f3_l /*float*/) {
        f3_l = x[&smooth_buf + {HI(i * 4),LO(i * 4)}]_l;
        top_ch_w = i;
      }
    }
    i++;
  }
  peak_measure(top_ch_w);
}

/* 101D6  seven or more point filter from the table at 1:190F  called from 1014E 10171 111C3 111E6 */
void derivative(R3R2R1)
{
  filt_src = R3;
  filt_src[1] = R2;
  filt_src[2] = R1;
  filt_i = 0;
  while (1) {
    if (filt_i >= 3) break;
    *(filt_dst_p + {HI(filt_i * 4),LO(filt_i * 4)})_l = 0;
    filt_i++;
  }
  filt_i = 3;
  while (1) {
    if (filt_i >= 0xF8) {
      break;
    }
    *(filt_dst_p + {HI(filt_i * 4),LO(filt_i * 4)})_l = 0;
    A = filt_i;
    R0 = p_range + 1;
    goto L10252;
    while (1) {
      A = A >> 1;
L10252:
      t1 = R0 - 1 != 0;
      R0 = R0 - 1;
      if (!t1) break;
    }
    filt_end = c[&tab_filter_no + A] * 2 + 5;
    filt_j_w = c[&tab_filter_no + A];
    while (1) {
      if (filt_j >= filt_end) {
        break;
      }
      t2 = {*[filt_dst_p + {HI(filt_i * 4),LO(filt_i * 4)}],*[filt_dst_p + {HI(filt_i * 4),LO(filt_i * 4)} + 1]_p};
      sub_11EA5(filt_coef_p, {HI(filt_width * 0x001C),LO(filt_width * 0x001C)} + filt_j * 2);
      A = filt_j + (filt_i - 2 - filt_width);
      R0 = 2;
      R6 = HI(filt_j + (filt_i - 2 - filt_width));
      while (1) {
        t3 = R0 - 1 != 0;
        R0 = R0 - 1;
        R6 = HI(R6A * 2);
        A = A * 2;
        if (!t3) break;
      }
      *({POP(),POP(),POP()})_l = pushed +. pushed *. {*[filt_src_p + R6A],*[filt_src_p + R6A + 1]_p};
      filt_j++;
    }
    t4 = {*[filt_dst_p + {HI(filt_i * 4),LO(filt_i * 4)}],*[filt_dst_p + {HI(filt_i * 4),LO(filt_i * 4)} + 1]_p};
    sub_11EA5(filt_coef_p, {HI(filt_width * 0x001C),LO(filt_width * 0x001C)} + filt_end * 2);
    *(filt_dst_p + {HI(filt_i * 4),LO(filt_i * 4)})_l = t4 /. float(BA);
    filt_i++;
  }
}

/* 103B0  called from 1012B 111A0 */
void smooth(R3R2R1)
{
  filt_src = R3;
  filt_src[1] = R2;
  filt_src[2] = R1;
  filt_i = 2;
  while (1) {
    if (filt_i >= 0xFA) {
      break;
    }
    if ((filt_i < 7)) {
      *(filt_dst_p + {HI(filt_i * 4),LO(filt_i * 4)})_l = {*[filt_src_p + {HI(filt_i * 4),LO(filt_i * 4)}],*[filt_src_p + {HI(filt_i * 4),LO(filt_i * 4)} + 1]_p};
    } else {
      A = filt_i;
      R0 = p_range + 1;
      goto L10423;
      while (1) {
        A = A >> 1;
L10423:
        t1 = R0 - 1 != 0;
        R0 = R0 - 1;
        if (!t1) break;
      }
      *(filt_dst_p + {HI(filt_i * 4),LO(filt_i * 4)})_l = float(c[&tab_smooth_coef + LO(c[&tab_filter_no + A] * 0x000E)]_w) *. {*[filt_src_p + {HI(filt_i * 4),LO(filt_i * 4)}],*[filt_src_p + {HI(filt_i * 4),LO(filt_i * 4)} + 1]_p};
      filt_j_w = c[&tab_filter_no + A] + 0x0100;
      while (1) {
        if ((filt_width + 1 < filt_j)) {
          break;
        }
        A = filt_i + filt_j;
        R0 = 2;
        R6 = rlc(0, carry(filt_i, filt_j));
        while (1) {
          t2 = R0 - 1 != 0;
          R0 = R0 - 1;
          R6 = HI(R6A * 2);
          A = A * 2;
          if (!t2) break;
        }
        R2R1 = filt_src[1]_w;
        A = filt_i - filt_j;
        R0 = 2;
        R3 = filt_src;
        R6 = HI(filt_i - filt_j);
        while (1) {
          t3 = R0 - 1 != 0;
          R0 = R0 - 1;
          R6 = HI(R6A * 2);
          A = A * 2;
          if (!t3) break;
        }
        *({POP(),POP(),POP()})_l = pushed +. (pushed +. {*[{R3,R2R1 + R6A}],*[{R3,R2R1 + R6A} + 1]_p}) *. float(c[filt_j * 2 + (LO(filt_width * 0x000E) + 0x18C9)]_w);
        filt_j++;
      }
      *(filt_dst_p + {HI(filt_i * 4),LO(filt_i * 4)})_l = {*[filt_dst_p + {HI(filt_i * 4),LO(filt_i * 4)}],*[filt_dst_p + {HI(filt_i * 4),LO(filt_i * 4)} + 1]_p} /. 10000f;
    }
    filt_i++;
  }
}

/* 105A3  called from 1084F 11266 */
R4R5R6R7 channel_to_energy_b1(R4R5R6R7)
{
  filt_src[2]_l = R4R5R6R7;
  if (p_range == 0) {
    filt_src[2]_l = filt_src[2]_l /. 2f;
  }
  energy_l = p_e0_l;
  energy_l = energy_l +. filt_src[2]_l *. p_e1_l;
  energy_l = energy_l +. filt_src[2]_l *. p_e2_l *. filt_src[2]_l;
  if ((energy_l < 0 /*float*/)) {
    energy_l = 0;
  }
  return energy_l;
}

/* 10650  centre, width and limits of one peak; 1 = rejected  called from 101D2 11246 */
R7 peak_measure(R6R7)
{
  filt_src = R6;
  filt_src[1] = R7;
  i = filt_src[1] - 3;
  while (1) {
    if ((filt_src_w + 2 < i)) {
      break;
    }
    if (x[&deriv1 + {HI(i * 4),LO(i * 4)}]_l >= 0 /*float*/) {
      if (0 == x[&deriv1 + {HI(i * 4),LO(i * 4)}]_l) {
        if (x[0x0A09 + {HI(i * 4),LO(i * 4)}]_l == {0 - x[&deriv1 + {HI(i * 4),LO(i * 4)}]_l,0 - x[&deriv1 + {HI(i * 4),LO(i * 4)}]_l,0 - x[&deriv1 + {HI(i * 4),LO(i * 4)}]_l,0 - x[&deriv1 + {HI(i * 4),LO(i * 4)}]_l}) goto L1071B;
        if ((x[0x0A09 + {HI(i * 4),LO(i * 4)}]_l < {0 - x[&deriv1 + {HI(i * 4),LO(i * 4)}]_l,0 - x[&deriv1 + {HI(i * 4),LO(i * 4)}]_l,0 - x[&deriv1 + {HI(i * 4),LO(i * 4)}]_l,0 - x[&deriv1 + {HI(i * 4),LO(i * 4)}]_l} /*float*/)) goto L1071B;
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
  if ((filt_src_w + 2 < i)) {
    return 1;
  }
  filt_src_w = i;
  this_ch_l = float(i);
  if (x[{HI(i * 4),5} + (LO(i * 4) + 0x0A00)]_l == x[0x0A09 + {HI(i * 4),LO(i * 4)}]_l) {
    return 1;
  }
  this_ch_l = this_ch_l +. x[&deriv1 + {HI(i * 4),LO(i * 4)}]_l /. (x[&deriv1 + {HI(i * 4),LO(i * 4)}]_l -. x[{HI(i * 4),9} + (LO(i * 4) + 0x0A00)]_l);
  if ((this_ch_l < 2f /*float*/)) {
    if (this_ch_l != 253f) {
      if (this_ch_l >= 253f /*float*/) {
        return 1;
      }
    }
  }
  t1 = channel_to_energy_b1(this_ch_l);
  f_target_l = t1;
  f_target_l = x[&res_const + p_range * 4]_l /. sqrt(f_target_l) *. f_target_l;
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
    if (!t2) break;
  }
  f_target_l = pushed /. float(R6A);
  f_target_l = f_target_l *. 0.015f;
  f_target_l = f_target_l +. 0.5f;
  search_width = LO(int(f_target_l));
  if ((0x00FC < filt_src_w + LO(int(f_target_l)))) {
    return 1;
  }
  i = filt_src[1] + 2;
  while (1) {
    if ((filt_src_w + search_width < i)) break;
    if (x[&deriv1 + {HI(i * 4),LO(i * 4)}]_l != 0) {
      if (x[&deriv1 + {HI(i * 4),LO(i * 4)}]_l >= 0 /*float*/) break;
    }
    i++;
  }
  pk_right = i;
  bg_right_l = x[&smooth_buf + {HI(pk_right * 4),LO(pk_right * 4)}]_l;
  if (search_width >= filt_src_w) {
    return 1;
  }
  i = filt_src[1] - 2;
  while (1) {
    if ((i < filt_src_w - search_width)) break;
    if ((x[&deriv1 + {HI(i * 4),LO(i * 4)}]_l < 0 /*float*/)) break;
    i--;
  }
  pk_left = i;
  bg_left_l = x[&smooth_buf + {HI(pk_left * 4),LO(pk_left * 4)}]_l;
  if (pk_left == pk_right) {
    return 1;
  }
  bg_slope_l = (bg_right_l -. bg_left_l) /. float(pk_right - pk_left);
  bg_offset_l = bg_left_l -. float(pk_left) *. bg_slope_l;
  A = filt_src[1];
  R0 = 2;
  R6 = filt_src;
  while (1) {
    t3 = R0 - 1 != 0;
    R0 = R0 - 1;
    R6 = HI(R6A * 2);
    A = A * 2;
    if (!t3) break;
  }
  step_a_l = x[&deriv1 + R6A]_l *. -1f;
  A = filt_src[1];
  R0 = 2;
  R6 = filt_src;
  while (1) {
    t4 = R0 - 1 != 0;
    R0 = R0 - 1;
    R6 = HI(R6A * 2);
    A = A * 2;
    if (!t4) break;
  }
  if ((x[&deriv2 + R6A] | x[0x0E06 + R6A] | x[0x0E07 + R6A] | x[0x0E08 + R6A]) == 0) {
    return 1;
  }
  A = filt_src[1];
  R0 = 2;
  R6 = filt_src;
  while (1) {
    t5 = R0 - 1 != 0;
    R0 = R0 - 1;
    R6 = HI(R6A * 2);
    A = A * 2;
    if (!t5) break;
  }
  step_a_l = pushed /. x[&deriv2 + R6A]_l;
  A = filt_src[1];
  R0 = 2;
  R6 = filt_src;
  while (1) {
    t6 = R0 - 1 != 0;
    R0 = R0 - 1;
    R6 = HI(R6A * 2);
    A = A * 2;
    if (!t6) break;
  }
  A = filt_src[1];
  R0 = 2;
  R6 = filt_src;
  while (1) {
    t7 = R0 - 1 != 0;
    R0 = R0 - 1;
    R6 = HI(R6A * 2);
    A = A * 2;
    if (!t7) break;
  }
  A = filt_src[1];
  R0 = 2;
  R6 = filt_src;
  while (1) {
    t8 = R0 - 1 != 0;
    R0 = R0 - 1;
    R6 = HI(R6A * 2);
    A = A * 2;
    if (!t8) break;
  }
  top_a_l = pushed +. x[&smooth_buf + R6A]_l;
  A = filt_src[1];
  R0 = 2;
  R6 = filt_src;
  while (1) {
    t9 = R0 - 1 != 0;
    R0 = R0 - 1;
    R6 = HI(R6A * 2);
    A = A * 2;
    if (!t9) break;
  }
  step_b_l = x[0x0A09 + R6A]_l *. -1f;
  A = filt_src[1];
  R0 = 2;
  R6 = filt_src;
  while (1) {
    t10 = R0 - 1 != 0;
    R0 = R0 - 1;
    R6 = HI(R6A * 2);
    A = A * 2;
    if (!t10) break;
  }
  if ((x[0x0E09 + R6A] | x[0x0E0A + R6A] | x[0x0E0B + R6A] | x[0x0E0C + R6A]) == 0) {
    return 1;
  }
  A = filt_src[1];
  R0 = 2;
  R6 = filt_src;
  while (1) {
    t11 = R0 - 1 != 0;
    R0 = R0 - 1;
    R6 = HI(R6A * 2);
    A = A * 2;
    if (!t11) break;
  }
  step_b_l = pushed /. x[0x0E09 + R6A]_l;
  A = filt_src[1];
  R0 = 2;
  R6 = filt_src;
  while (1) {
    t12 = R0 - 1 != 0;
    R0 = R0 - 1;
    R6 = HI(R6A * 2);
    A = A * 2;
    if (!t12) break;
  }
  top_b_l = x[0x0209 + R6A]_l;
  A = filt_src[1];
  R0 = 2;
  R6 = filt_src;
  while (1) {
    t13 = R0 - 1 != 0;
    R0 = R0 - 1;
    R6 = HI(R6A * 2);
    A = A * 2;
    if (!t13) break;
  }
  top_b_l = pushed +. (pushed +. x[0x0A09 + R6A]_l) *. step_b_l;
  t14 = fabs_b1(step_a_l);
  t15 = fabs_b1(step_b_l);
  if ((t15 < t14 /*float*/)) {
    pk_centre_l = 1f +. this_ch_l;
    pk_height_l = top_b_l -. bg_offset_l -. pk_centre_l *. bg_slope_l;
  } else {
    pk_centre_l = this_ch_l;
    pk_height_l = top_a_l -. bg_offset_l -. pk_centre_l *. bg_slope_l;
  }
  i = filt_src[1] - 1;
  while (1) {
    if ((i < pk_left)) {
      break;
    }
    half_level_l = float(i) *. bg_slope_l +. bg_offset_l +. pk_height_l /. 2f;
    if (x[&smooth_buf + {HI(i * 4),LO(i * 4)}]_l != half_level_l) {
      if (x[&smooth_buf + {HI(i * 4),LO(i * 4)}]_l >= half_level_l /*float*/) goto L10DB6;
    }
    half_left = i + 1;
    half_left_y_l = x[&smooth_buf + {HI((i + 1) * 4),LO((i + 1) * 4)}]_l;
    break;
L10DB6:
    i--;
  }
  i = filt_src[1] + 1;
  while (1) {
    if ((pk_right < i)) {
      break;
    }
    half_level_l = float(i) *. bg_slope_l +. bg_offset_l +. pk_height_l /. 2f;
    if (x[&smooth_buf + {HI(i * 4),LO(i * 4)}]_l != half_level_l) {
      if (x[&smooth_buf + {HI(i * 4),LO(i * 4)}]_l >= half_level_l /*float*/) goto L10E51;
    }
    half_right = i - 1;
    half_right_y_l = x[&smooth_buf + {HI((i - 1) * 4),LO((i - 1) * 4)}]_l;
    break;
L10E51:
    i++;
  }
  i = half_left;
  frac_left_l = half_left_y_l -. (float(i) *. bg_slope_l +. bg_offset_l +. pk_height_l /. 2f);
  f1_l = half_left_y_l -. x[0x0201 + {HI(half_left * 4),LO(half_left * 4)}]_l -. bg_slope_l;
  if ((f1 | f1[1] | f1[2] | f1[3]) == 0) {
    return 1;
  }
  frac_left_l = frac_left_l /. f1_l;
  i = half_right;
  frac_right_l = half_right_y_l -. (float(i) *. bg_slope_l +. bg_offset_l +. pk_height_l /. 2f);
  f1_l = half_right_y_l -. x[0x0209 + {HI(half_right * 4),LO(half_right * 4)}]_l +. bg_slope_l;
  if ((f1 | f1[1] | f1[2] | f1[3]) == 0) {
    return 1;
  }
  frac_right_l = frac_right_l /. f1_l;
  width_raw_l = float(half_right - half_left) +. frac_left_l +. frac_right_l;
  A = filt_src[1];
  R0 = p_range + 1;
  R6 = filt_src;
  goto L10FEE;
  while (1) {
    A = LO(R6A >> 1);
    R6 = R6 >> 1;
L10FEE:
    t16 = R0 - 1 != 0;
    R0 = R0 - 1;
    if (!t16) break;
  }
  this_fwhm_l = c[c[&tab_filter_no + R6A] * 0x000C + 0x0010]_l *. width_raw_l *. width_raw_l;
  A = filt_src[1];
  R0 = p_range + 1;
  R6 = filt_src;
  goto L11048;
  while (1) {
    A = LO(R6A >> 1);
    R6 = R6 >> 1;
L11048:
    t17 = R0 - 1 != 0;
    R0 = R0 - 1;
    if (!t17) break;
  }
  this_fwhm_l = pushed +. c[c[&tab_filter_no + R6A] * 0x000C + 0x0014]_l *. width_raw_l;
  A = filt_src[1];
  R0 = p_range + 1;
  R6 = filt_src;
  goto L11099;
  while (1) {
    A = LO(R6A >> 1);
    R6 = R6 >> 1;
L11099:
    t18 = R0 - 1 != 0;
    R0 = R0 - 1;
    if (!t18) break;
  }
  this_fwhm_l = pushed +. c[c[&tab_filter_no + R6A] * 0x000C + 0x0018]_l;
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
  raw_buf_l = 0;
  x0609_l = 0;
  x09F9_l = 0;
  x09FD_l = 0;
  x0A01_l = 0;
  i = 2;
  while (1) {
    if (i >= 0xFD) break;
    x[&raw_buf + {HI(i * 4),LO(i * 4)}]_l = float(x[i * 2 + 5]_w);
    i++;
  }
  filt_dst_p = &smooth_buf;
  smooth(&raw_buf);
  filt_dst_l = 0x020A0505;
  filt_coef[1]_w = 0x17B1;
  derivative(&smooth_buf);
  filt_dst_l = 0x020E0505;
  filt_coef[1]_w = 0x183D;
  derivative(&smooth_buf);
  k = 4;
  while (1) {
    k++;
    if (k >= 0xF8) {
      break;
    }
    if (x[0x0A01 + {HI(k * 4),LO(k * 4)}]_l == 0) continue;
    if ((x[0x0A01 + {HI(k * 4),LO(k * 4)}]_l < 0 /*float*/)) continue;
    if (x[0x0A09 + {HI(k * 4),LO(k * 4)}]_l != 0) {
      if (x[0x0A09 + {HI(k * 4),LO(k * 4)}]_l >= 0 /*float*/) continue;
    }
    t1 = peak_measure(k);
    if (t1 != 0) continue;
    x[&peak_ch + peak_count * 4]_l = this_ch_l;
    t2 = channel_to_energy_b1(this_ch_l);
    x[&peak_energy + peak_count * 4]_l = t2;
    if (x[&peak_energy + peak_count * 4]_l != 0) {
      if (x[&peak_energy + peak_count * 4]_l >= 0 /*float*/) goto L112A4;
    }
    continue;
L112A4:
    width_expected_l = x[&res_const + p_range * 4]_l;
    width_expected_l = width_expected_l /. sqrt(x[&peak_energy + peak_count * 4]_l);
    width_error_l = width_expected_l -. this_fwhm_l;
    width_error_l = width_error_l /. width_expected_l;
    if ((x[&peak_energy + peak_count * 4]_l < 144f /*float*/)) {
      width_error_l = 0;
    }
    if ((x[&peak_energy + peak_count * 4]_l < 160f /*float*/)) {
      width_error_l = 0;
    }
    t3 = fabs_b1(width_error_l);
    width_error_l = t3;
    if ((x[&peak_energy + peak_count * 4]_l < 300f /*float*/)) {
      f3_l = 0.35f;
    } else {
      f3_l = 0.25f;
    }
    if (width_error_l >= f3_l /*float*/) {
      continue;
    }
    if (peak_count >= 0x14) {
      continue;
    }
    x[&peak_fwhm + peak_count * 4]_l = this_fwhm_l;
    x[&peak_area + peak_count * 4]_l = 0;
    x[&peak_gross + peak_count * 4]_l = 0;
    j = pk_left;
    while (1) {
      if ((pk_right < j)) {
        break;
      }
      x[&raw_buf + {HI(j * 4),LO(j * 4)}]_l = float(x[j * 2 + 5]_w);
      line_y_l = float(j) *. bg_slope_l +. bg_offset_l;
      x[&raw_buf + {HI(j * 4),LO(j * 4)}]_l = x[&raw_buf + {HI(j * 4),LO(j * 4)}]_l -. line_y_l;
      if (x[&raw_buf + {HI(j * 4),LO(j * 4)}]_l != 0) {
        if (x[&raw_buf + {HI(j * 4),LO(j * 4)}]_l >= 0 /*float*/) {
          x[&peak_area + peak_count * 4]_l = x[&peak_area + peak_count * 4]_l +. x[&raw_buf + {HI(j * 4),LO(j * 4)}]_l;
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
    if ((x[&peak_energy + peak_count * 4]_l < 160f /*float*/)) {
      if (x[&peak_energy + peak_count * 4]_l != 140f) {
        if (x[&peak_energy + peak_count * 4]_l >= 140f /*float*/) {
          x[&peak_error + peak_count * 4]_l = 0.1f;
        }
      }
    }
    if ((x[&peak_error + peak_count * 4]_l < 0.2f /*float*/)) {
      x[&peak_from + peak_count] = pk_left;
      x[&peak_to + peak_count] = pk_right;
      x[&peak_used + peak_count] = 0;
      peak_count++;
    }
    k += 3;
  }
}

/* 1FE00  jump table of bank 1 */
void entry_peak_search()
{
  peak_search();
}

/* 1FE03 */
void entry_cs_peak_find()
{
  cs_peak_find();
}
